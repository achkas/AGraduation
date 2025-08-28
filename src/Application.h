#pragma once
#include "Config.h"
#include "Logger.h"
#include "Database.h"
#include "Spider.h"
#include "SearchEngine.h"

#include <iostream>
#include <thread>

class Application {
public:
    Application(const std::string& configFile);

    void run();    
    void Search();

private:
    Config config;
    Database db;
    Spider spider;
    std::shared_ptr<SearchEngine> searchEngine;
    std::thread spiderThread;
    std::thread serverThread;

    void startSpider();
};