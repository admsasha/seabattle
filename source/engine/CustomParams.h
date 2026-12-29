#pragma once

#include <string>
#include <unordered_map>
#include <any>

class CustomParams {
    private:
        std::unordered_map<std::string,std::any> params;

    public:
        void set(const std::string &key, std::any value){
            params[key] = value;
        }

        template<typename T>
        T get(const std::string &key){
            return std::any_cast<T>(params.at(key));
        }
};