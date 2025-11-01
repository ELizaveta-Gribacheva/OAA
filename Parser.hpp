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

#include <map>
#include <set>
#include <stdexcept>
#include <filesystem>
#include <fstream>

#include <cctype>

using namespace std;
namespace fs = filesystem;

struct Collection
{
    string name;
    map<string, map<int, vector<int>>> inverted_index;
    vector<string> documents;
};

class Parser
{
private:
    // Сховище для всіх колекцій, ключ - ім'я колекції
    map<string, Collection> collections_;

    string trim(string str)
    {
        str = regex_replace(str, regex("\\s+"), " ");
        auto start = find_if_not(str.begin(), str.end(), ::isspace);
        auto end = find_if_not(str.rbegin(), str.rend(), ::isspace).base();
        return string(start, end);
    }

    // split -> collection_of_words


    vector<string> collection_of_words(const string& str, char stop_moment)
    {
        vector<string> result;

        std::string part_str;
        std::istringstream split(str);

        while (getline(split, part_str, stop_moment))
        {
            part_str = trim(part_str);
            if (!part_str.empty())
            {
                result.push_back(part_str); //uppcase
            }
        }

        return result;
    }

    vector<string> tokenizeAndNormalize(const string& text)
    {
        vector<string> tokens;
        stringstream ss(text);
        string word;
        while (ss >> word)
        {
            transform(word.begin(), word.end(), word.begin(), ::tolower);
            word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
            if (!word.empty())
            {
                tokens.push_back(word);
            }
        }
        return tokens;
    }


    bool collectionNameSyntax(string name)
    {
        regex pattern("^[a-zA-Z][a-zA-Z0-9_]*$");
        return regex_match(name, pattern);
    }

    string extracValue(const vector<string>& parts, size_t start_index)
    {
        if (start_index >= parts.size())
        {
            throw runtime_error("No value");
        }

        string value;
        for (size_t i = start_index; i < parts.size(); i++)
        {
            if (!value.empty()) value += " ";
            value += parts[i];
        }

        // < 2 ( minimum of string is "" -> 2 symb)

        if (value.size() < 2 || value.front() != '"' || value.back() != '"')
        {
            throw std::runtime_error("Value is incorrect or without quotes");
        }

        return value.substr(1, value.size() - 2);
    }

    string collectionCreate(const vector<string>& parts)
    {
        if (parts.size() < 2)
        {
            throw runtime_error("No collection name");
        }

        std::string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name))
        {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }

        std::string directory_path = parts[3];
        Collection new_collection;
        new_collection.name = collection_name;
        int doc_id_counter = 0;

        for (const auto& entry : fs::directory_iterator(directory_path))
        {
            if (entry.is_regular_file() && entry.path().extension() == ".txt")
            {
                int current_doc_id = doc_id_counter++;
                new_collection.documents.push_back(entry.path().filename().string());

                std::ifstream file_stream(entry.path());
                std::string content((std::istreambuf_iterator<char>(file_stream)), std::istreambuf_iterator<char>());

                vector<string> tokens = tokenizeAndNormalize(content);
                for (int pos = 0; pos < tokens.size(); ++pos)
                {
                    new_collection.inverted_index[tokens[pos]][current_doc_id].push_back(pos);
                }
            }
        }

        collections_[collection_name] = new_collection;

        return "Collection " + collection_name + " has been created";
    }

    string collectionInsert(const vector<string>& parts)
    {
        if (parts.size() < 3)
        {
            throw runtime_error("Missing collection name or value");
        }

        string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name))
        {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }

        string value = extracValue(parts, 2);
        if (value.empty())
        {
            return "Warning: An empty document was not added.";
        }

        Collection& target_collection = collections_.at(collection_name);
        int new_doc_id = target_collection.documents.size();
        target_collection.documents.push_back("inserted_doc_" + to_string(new_doc_id));

        vector<string> tokens = tokenizeAndNormalize(value);

        for (int pos = 0; pos < tokens.size(); ++pos)
        {
            target_collection.inverted_index[tokens[pos]][new_doc_id].push_back(pos);
        }

        return "Data has been added to " + collection_name;
    }

    string collectionPrint(const std::vector<std::string>& parts)
    {

        if (parts.size() < 2)
        {
            throw std::runtime_error("Invalid command. Example: PRINT INDEX collection_name;");
        }

        string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name))
        {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }
        const auto& collection = collections_.at(collection_name);
        if (collection.inverted_index.empty())
        {
            return "Index for collection '" + collection_name + "' is empty.";
        }

        stringstream result_stream;

        result_stream << "Inverted Index for collection '" << collection_name << "':\n";
        for (const auto& [word, doc_map] : collection.inverted_index)
        {
            result_stream << "  '" << word << "':\n";
            for (const auto& [doc_id, positions] : doc_map)
            {
                result_stream << "    -> " << collection.documents[doc_id] << " at ( ";
                for (int pos : positions)
                {
                    result_stream << pos << " ";
                }
                result_stream << ")\n";
            }
        }
        return result_stream.str();
    }

    string collectioncSearch(const vector<string>& parts)
    {
        if (parts.size() < 2)
        {
            throw runtime_error("No collection name");
        }

        string collection_name = parts[1];
        if (!collectionNameSyntax(collection_name))
        {
            throw runtime_error("Invalid collection name '" + collection_name + "'");
        }

        const auto& collection = collections_.at(collection_name);
        stringstream result_stream;

        if (parts.size() == 2)
        {
            result_stream << "All documents in '" << collection_name << "': ";
            for (const auto& doc_name : collection.documents) result_stream << doc_name << "; ";
            return result_stream.str();
        }

        string query = extracValue(parts, 3);
        set<int> found_doc_ids;

        if (query.back() == '*')
        {
            string prefix = query.substr(0, query.length() - 1);
            prefix = tokenizeAndNormalize(prefix)[0];

            for (const auto& [word, doc_map] : collection.inverted_index)
            {
                if (word.rfind(prefix, 0) == 0)
                {
                    for (const auto& [doc_id, positions] : doc_map)
                    {
                        found_doc_ids.insert(doc_id);
                    }
                }
            }
        }

        else if (query.find('<') != string::npos && query.find('>') != string::npos)
        {
            regex re(R"x(\s*([^\s]+)\s*<\s*(\d+)\s*>\s*([^\s]+)\s*)x");
            smatch match;
            if (regex_match(query, match, re))
            {
                string word1 = tokenizeAndNormalize(match[1].str())[0];
                int N = stoi(match[2].str());
                string word2 = tokenizeAndNormalize(match[3].str())[0];

                if (collection.inverted_index.count(word1) && collection.inverted_index.count(word2))
                {
                    const auto& docs1 = collection.inverted_index.at(word1);
                    const auto& docs2 = collection.inverted_index.at(word2);

                    for (const auto& [doc_id, positions1] : docs1)
                    {
                        if (docs2.count(doc_id))
                        {
                            const auto& positions2 = docs2.at(doc_id);
                            bool match_found = false;
                            for (int p1 : positions1)
                            {
                                for (int p2 : positions2)
                                {
                                    if (abs(p1 - p2) <= N)
                                    {
                                        found_doc_ids.insert(doc_id);
                                        match_found = true;
                                        break;
                                    }
                                }
                                if (match_found)
                                {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                throw runtime_error("Invalid proximity search format. Use: \"word1\" <N> \"word2\"");
            }
        }

        else
        {
            vector<string> search_tokens = tokenizeAndNormalize(query);
            if (search_tokens.empty()) return "Nothing to search.";
            string search_word = search_tokens[0];

            if (collection.inverted_index.count(search_word))
            {
                for (const auto& [doc_id, positions] : collection.inverted_index.at(search_word))
                {
                    found_doc_ids.insert(doc_id);
                }
            }
        }

        if (found_doc_ids.empty())
        {
            return "No documents found for your query in '" + collection_name + "'.";
        }

        result_stream << "Query results in '" << collection_name << "': ";
        for (int doc_id : found_doc_ids)
        {
            result_stream << collection.documents[doc_id] << "; ";
        }
        return result_stream.str();
    }

    string collectionExit(const vector<string>& parts)
    {
        return "EXIT_PROGRAM";
    }



public:

    inline string parseCommand(const std::string& text)
    {
        string str = text;

        size_t position = text.find(';');
        if (position != string::npos)
        {
            str = str.substr(0, position);
        }

        str = trim(str);

        if (str.empty())
        {
            return "The string is empty or contains only gaps";
        }

        auto parts = collection_of_words(str, ' ');
        if (parts.empty())
        {
            return "Empty string";
        }

        string comman = parts[0];
        string command = comman;
        transform(command.begin(), command.end(), command.begin(), ::toupper);


        try
        {
            std::unordered_map<std::string,
                std::function<std::string(const vector<string>&)>> commands =
            {
                    {"CREATE", [this](auto& p) { return this->collectionCreate(p); }},
                    {"INSERT", [this](auto& p) { return this->collectionInsert(p); }},
                    {"PRINT_INDEX",  [this](auto& p) { return this->collectionPrint(p); }},
                    {"SEARCH", [this](auto& p) { return this->collectioncSearch(p); }},
                    {"EXIT", [this](auto& p) { return this->collectionExit(p); }}

            };

            auto it = commands.find(command);
            if (it != commands.end())
            {
                return it->second(parts);
            }
            else
            {
                return "Unknown command '" + command + "'";
            }
        }
        catch (const std::exception& e)
        {
            return "Error: " + std::string(e.what());
        }
    }

};
