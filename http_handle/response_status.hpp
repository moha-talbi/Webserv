// #pragma once
#ifndef ERROR_RESPONSE_HPP
#define ERROR_RESPONSE_HPP

// #include "Request.hpp"
#include <string>

class response_status
{
    private:
        int code;
        std::string msg;

    public:
        response_status(int, std::string);

        void set_response_code(int);
        void set_response_msg(std::string);

        int get_response_code(void);
        std::string get_response_msg(void);
};

#endif