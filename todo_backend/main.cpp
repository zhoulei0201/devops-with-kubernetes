#include <iostream>
#include <string>
#include <vector>
#include <mutex>
#include <cstdlib>
#include "httplib.h"

std::vector<std::string> todos = {
    "Learn Kubernetes",
    "Complete exercises",
    "Read a book"
};

std::mutex todos_mutex;
int main() {
    const char* port_env = std::getenv("PORT");
    const char* length_env = std::getenv("TODO_MAX_LENGTH");

    if (port_env == nullptr || length_env == nullptr) {
        std::cerr << "Missing environment variables" << std::endl;
        return 1;
    }

    int port = std::stoi(port_env);
    int max_length = std::stoi(length_env);
    httplib::Server svr;
    svr.Get("/todos", [](const httplib::Request& req,
                        httplib::Response& res) {
                            std::lock_guard<std::mutex> lock(todos_mutex);

                            std::string body;

                            for (const auto& todo : todos) {
                                body += todo + "\n";
                            }

                            res.set_content(body, "text/plain");

    });
    svr.Post("/todos", [max_length](const httplib::Request& req,
                        httplib::Response& res) {
                            std::string todo = req.body;
                            if (todo.empty() || todo.size() >  max_length ||
                                todo.find_first_of("\r\n") != std::string::npos) {
                                res.status = 400;
                                res.set_content("Invalid todo", "text/plain");
                                return;
                            }
                            {
                            std::lock_guard<std::mutex> lock(todos_mutex);
                            todos.push_back(todo);
                            }
                            res.status = 201;
                            res.set_content("Todo created", "text/plain");
                            
    });

    std::cout << "Todo backend started on port "<< port 
          << std::endl;

    svr.listen("0.0.0.0", port);

    return 0;
}