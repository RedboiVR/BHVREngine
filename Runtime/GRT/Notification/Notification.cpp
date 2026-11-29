/*
    BHVR's Notification system implementation.
*/
#pragma once
#include "Notification.hpp"
#include <iostream>
#include <cstdlib>

namespace BHVR::Notification {
    void WriteMessage(Type type, const char *MSG){
        switch(type) {
            case Type::LOG:
                std::cerr << "$ " << MSG << '\n';
                break;
            case Type::WARNING:
                std::cerr << "# " << MSG << '\n';
                break;
            case Type::LIGHT_ERROR:
                std::cerr << "! " << MSG << '\n';
                break;
            case Type::FATAL_ERROR:
                std::cerr << "!! " << MSG << '\n';
                std::exit(EXIT_FAILURE);
        }
    }
}