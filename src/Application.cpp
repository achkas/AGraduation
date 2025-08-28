#include "Application.h"

Application::Application(const std::string& configFile)
    : config(configFile),
    db(
        config.get("database.db_host"),
        config.get("database.db_port"),
        config.get("database.db_name"),
        config.get("database.db_user"),
        config.get("database.db_password")
    ),
    spider(
        db,
        config.get("spider.start_url"),
        std::stoi(config.get("spider.recursion_depth"))
    ),
    searchEngine(std::make_shared<SearchEngine>(db, std::stoi(config.get("server.server_port"))))
{
    config.validateConfig();
}

void Application::run() 
{
    try {
        std::cout << "Application started." << std::endl;

        spiderThread = std::thread(&Application::startSpider, this);

        serverThread = std::thread(&SearchEngine::run, searchEngine.get());

        if (spiderThread.joinable())
        {
            spiderThread.join();
        }

        Logger::log("Spider completed. Search Engine is running at: http://localhost:" + config.get("server.server_port"));

        Logger::log("Press Enter to stop the server...");
        std::cin.get();

        searchEngine->stop();

        if (serverThread.joinable()) {
            serverThread.join();
        }

        Logger::log("Application finished.");
    }
    catch (const std::exception& e) {
        Logger::logError("Error running application: " + std::string(e.what()));
    }
}

void Application::startSpider() {
    try {
        Logger::log("Starting Spider...");
        spider.run();
    }
    catch (const std::exception& e) {
        Logger::log("Error in Spider: " + std::string(e.what()));
    }
}



void Application::Search()
{
    try {
        serverThread = std::thread(&SearchEngine::run, searchEngine.get());     

        Logger::log("Press Enter to exit...");
        std::cin.get();

        searchEngine->stop();

        if (serverThread.joinable()) {
            serverThread.join();
        }
    }
    catch (const std::exception& e) {
        Logger::logError("Error running HTML Search Engine: " + std::string(e.what()));
    }
}
