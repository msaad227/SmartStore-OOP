#pragma once
#include <stdexcept>
#include <string>

using namespace std;

class InvalidTransactionException : public runtime_error {
public:
    InvalidTransactionException(const string& msg) : runtime_error(msg) {}
}; 
