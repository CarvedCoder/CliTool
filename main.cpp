#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>

void PrintHelp(const std::string& prgm_name){
    std::cout << "Usage : " << prgm_name << " <command> [arguments] \n"
              << "Available commands :- \n"
              << prgm_name << " help  -- shows this help menu \n"
              << prgm_name << " copy <source file> <destination file>  -- copies the target file to the destination file (creates one if you don't have the file)\n";
}

bool copy_file(const std::string& src,const std::string& des){
    std::ifstream inFile(src);
    if(!inFile){
        std::cout << "src file '" << src << "' not found\n";
        return false;
    }
    std::ofstream outFile(des);
    if(!outFile){
        std::cout << "Couldn't open/create file '" << des <<"'\n";
        return false;
    }
    std::string line;
    while (std::getline(inFile,line)){
        outFile << line <<"\n";
    }
    std::cout << "Copied the contents of '" << src <<"' to '" << des << "'\n";
    return true;
}



int main(int argc , char**argv){ 
    std::vector<std::string> args;
    for (int i =0; i < argc;i++){
        args.push_back(std::string(argv[i]));
    }

    std::string command = args[1];
    std::string prgm_name = args[0];

    if(argc == 1){
        std::cerr << "No argument is passed\n";
        PrintHelp(prgm_name);
    }
    
    std::map<std::string,std::function<int(std::vector<std::string>)>> commands;
    
    commands["help"] = [&](std::vector<std::string> cmd_args) -> int{
        PrintHelp(prgm_name);
        return 0;
    };

    commands["copy"] = [&](std::vector<std::string> cmd_args) -> int{
        if(cmd_args.size() != 4){
            std::cout << "Usage: " << prgm_name << " copy <source_file> <destination_file>\n";
            return 1;
        }
        std::string src = args[2];
        std::string des = args[3];
        return copy_file(src, des) ? 0:1;
                
    };
    if (commands.find(command)!= commands.end()){
        return commands[command](args);
    }
    else {
        std::cout << "Unknown command: " << command << "\n";
        PrintHelp(prgm_name);
        return 1;
    }
}
