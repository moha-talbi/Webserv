#include "response_status.hpp"

response_status::response_status(int code, std::string msg)
    : code(code)
    , msg(msg)
{}

void response_status::set_response_code(int code)
{
    this->code = code;
}

void response_status::set_response_msg(std::string msg)
{
    this->msg = msg;
}

int response_status::get_response_code(void)
{
    return code;
}

std::string response_status::get_response_msg(void)
{
    return msg;
}