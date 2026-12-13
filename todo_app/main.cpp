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
bool download_image(const std::string& image_dir) {
    fs::path temp_path = fs::path(image_dir) / "todo-image.tmp";
    fs::path image_path = fs::path(image_dir) / "todo-image.jpg";

    int result = std::system(
        "curl -L --fail "
        "--max-time \"$IMAGE_DOWNLOAD_TIMEOUT\" "
        "-o \"$IMAGE_DIR/todo-image.tmp\" "
        "-- \"$IMAGE_URL\""
    );

    if (result != 0) {
        fs::remove(temp_path);
        return false;
    }

    fs::rename(temp_path, image_path);
    return true;
}
bool image_expired(const std::string& image_dir,
                   int cache_minutes) {

    fs::path image_path =
        fs::path(image_dir) / "todo-image.jpg";

    if (!fs::exists(image_path))
        return true;

    auto last = fs::last_write_time(image_path);
    auto now = fs::file_time_type::clock::now();

    return now - last >=
           std::chrono::minutes(cache_minutes);
}
std::string fetch_todos(const std::string& host, int port) {
    httplib::Client cli(host, port);

    auto res = cli.Get("/todos");

    if (res && res->status == 200)
        return res->body;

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
std::string render_todos(const std::string& host, int port) {

    std::istringstream stream(fetch_todos(host, port));

    std::string todo;
    std::string html;

    while (std::getline(stream, todo)) {
        html += "<li>" + escape_html(todo) + "</li>\n";
    }

    return html;
}
int main() {

    const char* env_port = std::getenv("PORT");

    if (env_port == nullptr) {
        std::cerr << "PORT is not set" << std::endl;
        return 1;
    }

    int port = std::stoi(env_port);
    const char* env_backend_host = std::getenv("BACKEND_HOST");
    const char* env_backend_port = std::getenv("BACKEND_PORT");

    if (env_backend_host == nullptr ||
        env_backend_port == nullptr) {
        std::cerr << "Missing backend configuration"
                << std::endl;
        return 1;
    }

    std::string backend_host = env_backend_host;
    int backend_port = std::stoi(env_backend_port);
    const char* env_image_url = std::getenv("IMAGE_URL");
    const char* env_image_dir = std::getenv("IMAGE_DIR");
    const char* env_cache_minutes = std::getenv("IMAGE_CACHE_MINUTES");
    const char* env_timeout = std::getenv("IMAGE_DOWNLOAD_TIMEOUT");

    if (env_image_url == nullptr ||
        env_image_dir == nullptr ||
        env_cache_minutes == nullptr ||
        env_timeout == nullptr) {
        std::cerr << "Missing image configuration" << std::endl;
        return 1;
    }

    std::string image_dir = env_image_dir;
    int cache_minutes = std::stoi(env_cache_minutes);
    const char* env_max_length = std::getenv("TODO_MAX_LENGTH");

    if (env_max_length == nullptr) {
        std::cerr << "TODO_MAX_LENGTH is not set"
                << std::endl;
        return 1;
    }

    int max_length = std::stoi(env_max_length);
    if (image_expired(image_dir, cache_minutes)) {
        if (!download_image(image_dir)) {
            std::cerr << "Failed to download image" << std::endl;
            return 1;
        }
    }
    httplib::Server svr;
    svr.Get("/", [backend_host, backend_port, max_length](
        const httplib::Request& req,
        httplib::Response& res) {

        std::string html = R"(
            <html>
                <body>
                    <h1>Todo App</h1>
                    <img src="/image" width="500">
                    <form action="/todos" method="post">
                        <input type="text" name="content"
        )";

        html += "maxlength=\"" + std::to_string(max_length) + "\"";

        html += R"(
                        placeholder="Enter a todo" required>
                        <button type="submit">Send</button>
                    </form>
                    <ul>
        )";

        html += render_todos(backend_host, backend_port);

        html += R"(
                    </ul>
                </body>
            </html>
        )";

        res.set_content(html, "text/html");
    });
    svr.Get("/image", [image_dir, cache_minutes](
                    const httplib::Request& req,
                    httplib::Response& res) {

        std::lock_guard<std::mutex> lock(image_mutex);

        fs::path image_path =
            fs::path(image_dir) / "todo-image.jpg";

        if (image_expired(image_dir, cache_minutes)) {
            if (!download_image(image_dir) &&
                !fs::exists(image_path)) {
                res.status = 502;
                return;
            }
        }

        std::ifstream file(image_path, std::ios::binary);

        if (!file) {
            res.status = 500;
            return;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();

        res.set_content(buffer.str(), "image/jpeg");
    });
    svr.Post("/todos", [backend_host, backend_port](const httplib::Request& req,
                        httplib::Response& res) {
        if (!req.has_param("content")) {
            res.status = 400;
            return;
        }

        std::string todo = req.get_param_value("content");

        httplib::Client cli(backend_host, backend_port);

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
    if (!svr.bind_to_port("0.0.0.0", port)) {
        std::cerr << "Failed to bind port " << port << std::endl;
        return 1;
    }
    std::cout << "Server started in port " << port << std::endl;
    svr.listen_after_bind();
    return 0;

}