//
//  main.cpp
//  ooa
//
//  Created by Elizaveta Gribacheva on 06.10.2025.
//

#include <iostream>
#include <string>
#include <vector>

#include "Parser.hpp"
#define COLOR_BLUE "\033[34m"
#define COLOR_RESET "\033[0m"



using namespace std;

//int main(int argc, const char * argv[]) {
//    
//    std::cout << "Hello, World!\n";
//    return 0;
//}
string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    return str.substr(start, end - start + 1);
}

string readMultiLineInput() {
    vector<string> lines;
    string line;
    bool first_line = true;
    
    while (true) {
        if (first_line) {
            cout << "> ";
            first_line = false;
        } else {
            cout << "... ";
        }
        
        if (!getline(cin, line)) {
            return "EXIT";
        }
        
        size_t start = line.find_first_not_of(" \t\n\r");
                if (start != string::npos) {
                    line = line.substr(start);
                }
                if (!line.empty()) {
                    lines.push_back(line);
                    if (line.find(';') != string::npos) {
                        break;
                    }
                }
            }
            
            string result;
            for (size_t i = 0; i < lines.size(); ++i) {
                if (i > 0) result += " ";
                result += lines[i];
            }
            
            return result;
        }

string highlightCommand(const string& input) {
    size_t first_space = input.find(' ');
    
    if (first_space == string::npos) {
        return COLOR_BLUE + input + COLOR_RESET;
    }
    
    string command = input.substr(0, first_space);
    string rest = input.substr(first_space);
    
    return COLOR_BLUE + command + COLOR_RESET + rest;
}



int main() {
    Parser parser;
    
//    cout << "==========================================" << endl;
//    cout << "Collection of text documents with full-text search capability " << endl;
//    cout << "==========================================" << endl;
//    cout << "Available commands:" << endl;
//    cout << "  CREATE collection_name;" << endl;
//    cout << "  INSERT collection_name \"value\";" << endl;
//    cout << "  PRINT_INDEX collection_name;" << endl;
//    cout << "  SEARCH collection_name [WHERE query];" << endl;
//    cout << "  EXIT" << endl;
//    cout << "==========================================" << endl;
//
//    cout << "Your commands: \n" << endl;

    const std::string RESET = "\033[0m";
    const std::string BOLD = "\033[1m";
    const std::string UNDERLINE = "\033[4m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[38;5;218m" ;
    const std::string YELLOW = "\033[38;5;199m";
    const std::string BLUE = "\033[34m";


    std::cout << BOLD << BLUE << "==========================================" << RESET << std::endl;
    std::cout << BOLD << GREEN << "Collection of text documents with full-text search capability " << RESET << std::endl;
    std::cout << BOLD << BLUE << "==========================================" << RESET << std::endl;
    std::cout << BOLD << "Available commands:" << RESET << std::endl;
    cout << "  " << YELLOW << "CREATE collection_name;" << RESET << std::endl;
    cout << "  " << YELLOW << "INSERT collection_name \"value\";" << RESET << std::endl;
    cout << "  " << YELLOW << "PRINT_INDEX collection_name;" << RESET << std::endl;
    cout << "  "<< YELLOW <<"SEARCH collection_name [WHERE query];" << RESET << endl;
    cout << "  " << YELLOW << "EXIT" << RESET << std::endl;
    cout << BOLD << BLUE << "==========================================" << RESET << std::endl;

    cout << BOLD << "Your commands: " << RESET << "\n" << std::endl;


    while (true) {
        string input = readMultiLineInput();
        
        if (input.empty()) {
            continue;
        }


        cout << highlightCommand(input) << endl;
        
  
        string result = parser.parseCommand(input);
        if (result == "EXIT_PROGRAM") {
           cout << "The end" << endl;
           break;
       }
        cout << result << endl;
        cout << endl;
    }
            
        return 0;
        

}
