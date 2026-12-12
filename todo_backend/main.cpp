#include <iostream>
#include <string>
#include <vector>
#include <mutex>
#include "httplib.h"

std::vector<std::string> todos = {
    "Learn Kubernetes",
    "Complete exercises",
    "Read a book"
};

std::mutex todos_mutex;
int main() {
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
    svr.Post("/todos", [](const httplib::Request& req,
                        httplib::Response& res) {
                            std::string todo = req.body;
                            if (todo.empty() || todo.size() > 140 ||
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

    std::cout << "Todo backend started on port 3000"
          << std::endl;

    svr.listen("0.0.0.0", 3000);

    return 0;
}