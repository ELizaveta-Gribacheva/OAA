//
//  Parser.hpp
//  ooa
//
//  Created by Elizaveta Gribacheva on 07.10.2025.
//
#pragma once

#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

#include <regex>
#include <functional>
#include <unordered_map>


using namespace std;

class Parser {
private:

    string trim(string str) {
        str = regex_replace(str, regex("\\s+"), " ");
        auto start = find_if_not(str.begin(), str.end(), ::isspace);
        auto end = find_if_not(str.rbegin(), str.rend(), ::isspace).base();
        return string(start, end);
    }
    
        // split -> collection_of_words
    
    
    vector<string> collection_of_words(const string& str, char stop_moment) {
        vector<string> result;
        
        std::string part_str;
        std::istringstream split(str);
        
        while (getline(split, part_str, stop_moment)) {
            part_str = trim(part_str);
            if (!part_str.empty()) {
                result.push_back(part_str); //uppcase
            }
        }
        
        return result;
    }

    
    bool collectionNameSyntax(string name) {
            regex pattern("^[a-zA-Z][a-zA-Z0-9_]*$");
            return regex_match(name, pattern);
        }
        
    string extracValue(const vector<string>& parts, size_t start_index) {
        if (start_index >= parts.size()) {
            throw runtime_error("No value");
        }

        string value;
        for (size_t i = start_index; i < parts.size(); i++) {
            if (!value.empty()) value += " ";
            value += parts[i];
        }
        
        // < 2 ( minimum of string is "" -> 2 symb)
        
        if (value.size() < 2 || value.front() != '"' || value.back() != '"') {
            throw std::runtime_error("Value is incorrect or without quotes");
        }

        return value.substr(1, value.size() - 2);
    }
    
    string collectionCreate(const vector<string>& parts) {
        if (parts.size() < 2) {
            throw runtime_error("No collection name");
        }
        
        std::string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name)) {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }
        
        return "Collection " + collection_name + " has been created";
    }
    
    string collectionInsert(const vector<string>& parts) {
        if (parts.size() < 3) {
            throw runtime_error("Missing collection name or value");
        }
        
        string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name)) {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }
        
        string value = extracValue(parts, 2);
        
        return "Data has been added to " + collection_name;
    }
            
    string collectionPrint(const std::vector<std::string>& parts) {
        
        if (parts.size() < 2) {
            throw std::runtime_error("Invalid command. Example: PRINT INDEX collection_name;");
        }
        
        string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name)) {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }
        
        return "Index for collection: " + collection_name;
    }
    
    string collectioncSearch(const vector<string>& parts) {
            if (parts.size() < 2) {
                throw runtime_error("No collection name");
            }
            
            string collection_name = parts[1];
            if (!collectionNameSyntax(collection_name)) {
                throw runtime_error("Invalid collection name '" + collection_name + "'");
            }

        if (parts.size() >= 4 && parts[2] == "WHERE") {
               string query = extracValue(parts, 3);
               return "Searching in '" + collection_name + "' for keyword: " + query;
           }
           else {
               return "Data from collection: " + collection_name;
           }
        }
    string collectionExit(const vector<string>& parts) {
            return "EXIT_PROGRAM"; 
        }
    
    
    
public:
    
    inline string parseCommand(const std::string& text) { //text
        string str = text;

        size_t position = text.find(';');
        if (position != string::npos) {
            str = str.substr(0, position);
        }
        
        str = trim(str);
        
        if (str.empty()) {
            return "The string is empty or contains only gaps";
        }
        
        auto parts = collection_of_words(str, ' ');
        if (parts.empty()) {
            return "Empty string";
        }

        string comman = parts[0];
        string command = comman;
        transform(command.begin(), command.end(), command.begin(), ::toupper);
                    
        
        try {
            std::unordered_map<std::string,
            std::function<std::string(const vector<string>&)>> commands = {
                {"CREATE", [this](auto&  p) { return this->collectionCreate(p); }},
                {"INSERT", [this](auto& p) { return this->collectionInsert(p); }},
                {"PRINT_INDEX",  [this](auto& p) { return this->collectionPrint(p); }},
                {"SEARCH", [this](auto& p) { return this->collectioncSearch(p); }},
                {"EXIT", [this](auto& p) { return this->collectionExit(p); }}
                
            };
            
            auto it = commands.find(command);
            if (it != commands.end()) {
                return it->second(parts);
            } else {
                return "Unknown command '" + command + "'";
                }
            }
            catch (const std::exception& e) {
                return "Error: " + std::string(e.what());
            }
        }

};

