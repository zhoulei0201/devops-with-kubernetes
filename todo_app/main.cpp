#include <iostream>
#include <cstdlib>
#include <string>
#include "httplib.h"
#include <filesystem>
#include <chrono>
#include <fstream>
#include <sstream>
#include <mutex>

std::mutex image_mutex;
namespace fs = std::filesystem;
bool download_image() {
    int result = std::system(
        "curl -L --fail --max-time 30 "
        "https://picsum.photos/1200 "
        "-o /data/todo-image.tmp"
    );

    if (result != 0) {
        fs::remove("/data/todo-image.tmp");
        return false;
    }

    fs::rename("/data/todo-image.tmp",
               "/data/todo-image.jpg");

    return true;
}
bool image_expired() {
    if (!fs::exists("/data/todo-image.jpg")) {
        return true;
    }

    auto last = fs::last_write_time("/data/todo-image.jpg");
    auto now = fs::file_time_type::clock::now();

    return now - last >= std::chrono::minutes(10);
}
std::string fetch_todos() {
    httplib::Client cli("todo-backend-svc", 2345);

    auto res = cli.Get("/todos");

    if (res && res->status == 200) {
        return res->body;
    }

    return "";
}
std::string escape_html(const std::string& text) {
    std::string result;

    for (char c : text) {
        switch (c) {
            case '&': result += "&amp;"; break;
            case '<': result += "&lt;"; break;
            case '>': result += "&gt;"; break;
            default: result += c;
        }
    }

    return result;
}
std::string render_todos() {
    std::istringstream stream(fetch_todos());

    std::string todo;
    std::string html;

    while (std::getline(stream, todo)) {
        html += "<li>" + escape_html(todo) + "</li>\n";
    }

    return html;
}
int main() {
    if (image_expired()) {
        if (!download_image()) {
            std::cerr << "Failed to download image" << std::endl;
            return 1;
        }
    }
    const char* env_port = std::getenv("PORT");
    int port = 8080;
    if (env_port != nullptr) {
    port = std::stoi(env_port);
}
    httplib::Server svr;
    svr.Get("/", [](const httplib::Request& req,
                    httplib::Response& res) {

        std::string html = R"(
            <html>
                <body>
                    <h1>Todo App</h1>
                    <img src="/image" width="500">

                <form action="/todos" method="post">
                    <input type="text" name="content"
                        maxlength="140"
                        placeholder="Enter a todo" required>
                    <button type="submit">Send</button>
                </form>

                    <ul>
        )";

        html += render_todos();

        html += R"(
                    </ul>
                </body>
            </html>
        )";

        res.set_content(html, "text/html");
    });
    svr.Post("/todos", [](const httplib::Request& req,
                        httplib::Response& res) {
        if (!req.has_param("content")) {
            res.status = 400;
            return;
        }

        std::string todo = req.get_param_value("content");

        httplib::Client cli("todo-backend-svc", 2345);

        auto result = cli.Post("/todos", todo, "text/plain");
        if (!result) {
            res.status = 503;
            res.set_content("Backend unavailable", "text/plain");
            return;
        }

        if (result->status != 201) {
            res.status = result->status;
            res.set_content(result->body, "text/plain");
            return;
        }
        res.set_redirect("/", 303);
        

    });
    svr.Get("/image", [](const httplib::Request& req,
                        httplib::Response& res) {
        std::lock_guard<std::mutex> lock(image_mutex);
        if (image_expired()) {
            if (!download_image() &&
                !fs::exists("/data/todo-image.jpg")) {
                res.status = 502;
                return;
            }
        }
        std::ifstream file("/data/todo-image.jpg",
                   std::ios::binary);

        if (!file) {
            res.status = 500;
            return;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();

        res.set_content(buffer.str(), "image/jpeg");
    });
    if (!svr.bind_to_port("0.0.0.0", port)) {
        std::cerr << "Failed to bind port " << port << std::endl;
        return 1;
    }
    std::cout << "Server started in port " << port << std::endl;
    svr.listen_after_bind();

}