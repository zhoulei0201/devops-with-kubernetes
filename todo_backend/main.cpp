#include <iostream>
#include <string>
#include <vector>
#include <mutex>
#include <cstdlib>
#include "httplib.h"
#include <libpq-fe.h>
#include <memory>
#include <stdexcept>
#include <thread>
#include <chrono>
using Connection =
    std::unique_ptr<PGconn, decltype(&PQfinish)>;

using Result =
    std::unique_ptr<PGresult, decltype(&PQclear)>;
std::vector<std::string> todos = {
    "Learn Kubernetes",
    "Complete exercises",
    "Read a book"
};
Connection connect_db() {
    const char* keys[] = {
        "host",
        "port",
        "dbname",
        "user",
        "password",
        "connect_timeout",
        nullptr
    };

    const char* values[] = {
        std::getenv("POSTGRES_HOST"),
        "5432",
        std::getenv("POSTGRES_DB"),
        std::getenv("POSTGRES_USER"),
        std::getenv("POSTGRES_PASSWORD"),
        "5",
        nullptr
    };

    Connection conn(
        PQconnectdbParams(keys, values, 0),
        &PQfinish
    );

    if (!conn || PQstatus(conn.get()) != CONNECTION_OK) {
        throw std::runtime_error("Database connection failed");
    }

    return conn;
}
void init_db() {
    auto conn = connect_db();

    Result result(
        PQexec(conn.get(),
            "CREATE TABLE IF NOT EXISTS todos ("
            "id BIGSERIAL PRIMARY KEY,"
            "content TEXT NOT NULL)"
        ),
        &PQclear
    );

    if (!result ||
        PQresultStatus(result.get()) != PGRES_COMMAND_OK) {
        throw std::runtime_error("Initialization failed");
    }
}
std::string get_todos() {
    auto conn = connect_db();

    Result result(
        PQexec(conn.get(),
            "SELECT content FROM todos ORDER BY id"
        ),
        &PQclear
    );

    if (!result ||
        PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error("Query failed");
    }

    std::string body;

    for (int i = 0; i < PQntuples(result.get()); i++) {
        body += PQgetvalue(result.get(), i, 0);
        body += "\n";
    }

    return body;
}
void add_todo(const std::string& todo) {
    auto conn = connect_db();

    const char* values[] = {
        todo.c_str()
    };

    Result result(
        PQexecParams(
            conn.get(),
            "INSERT INTO todos (content) VALUES ($1)",
            1,
            nullptr,
            values,
            nullptr,
            nullptr,
            0
        ),
        &PQclear
    );

    if (!result ||
        PQresultStatus(result.get()) != PGRES_COMMAND_OK) {
        throw std::runtime_error("Insert failed");
    }
}
std::mutex todos_mutex;
int main() {
    const char* port_env = std::getenv("PORT");
    const char* length_env = std::getenv("TODO_MAX_LENGTH");

    if (port_env == nullptr || length_env == nullptr) {
        std::cerr << "Missing environment variables" << std::endl;
        return 1;
    }
    if (!std::getenv("POSTGRES_HOST") ||
        !std::getenv("POSTGRES_DB") ||
        !std::getenv("POSTGRES_USER") ||
        !std::getenv("POSTGRES_PASSWORD")) {
        std::cerr << "Missing database configuration\n";
        return 1;
    }

    int port = std::stoi(port_env);
    int max_length = std::stoi(length_env);
    while (true) {
        try {
            init_db();
            std::cout << "Database initialized" << std::endl;
            break;
        } catch (const std::exception&) {
            std::cerr << "Waiting for database...\n";
            std::this_thread::sleep_for(
                std::chrono::seconds(2)
            );
        }
    }
    httplib::Server svr;
    svr.Get("/todos", [](const httplib::Request& req,
                     httplib::Response& res) {
        try {
            res.set_content(get_todos(), "text/plain");
        } catch (const std::exception&) {
            res.status = 503;
            res.set_content("Database unavailable", "text/plain");
        }
    });
    svr.Post("/todos", [max_length](const httplib::Request& req,
                               httplib::Response& res) {
        std::string todo = req.body;
        std::cout << "[INFO] Received todo: "
          << todo
          << " length=" << todo.size()
          << std::endl;
        if (todo.empty() ||
            todo.size() > static_cast<size_t>(max_length) ||
            todo.find_first_of("\r\n") != std::string::npos ||
            todo.find('\0') != std::string::npos) {

            std::cerr << "[WARN] Rejected todo: "
                    << todo
                    << " length=" << todo.size()
                    << " status=400"
                    << std::endl;

            res.status = 400;
            res.set_content("Invalid todo", "text/plain");
            return;
        }

        try {
            add_todo(todo);

            std::cout << "[INFO] Todo created: "
                    << todo
                    << " status=201"
                    << std::endl;

            res.status = 201;
            res.set_content("Todo created", "text/plain");

        } catch (const std::exception& e) {

            std::cerr << "[ERROR] Database operation failed: "
                    << e.what()
                    << " status=503"
                    << std::endl;

            res.status = 503;
            res.set_content("Database unavailable", "text/plain");
        }
});

    std::cout << "Todo backend started on port "<< port 
          << std::endl;

    svr.listen("0.0.0.0", port);

    return 0;
}