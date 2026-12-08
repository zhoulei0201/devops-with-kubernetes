#include <iostream>
#include <cstdlib>
#include <string>
#include "httplib.h"

int main() {
    const char* env_port = std::getenv("PORT");
    int port = 8080;
    if (env_port != nullptr) {
    port = std::stoi(env_port);
}
    httplib::Server svr;
    svr.Get("/",[](const httplib::Request& req,httplib::Response& res){
        res.set_content("<h1>Todo App<h1>","text/html");
    });
    if (!svr.bind_to_port("0.0.0.0", port)) {
        std::cerr << "Failed to bind port " << port << std::endl;
        return 1;
    }
    std::cout << "Server started in port " << port << std::endl;
    svr.listen_after_bind();

}