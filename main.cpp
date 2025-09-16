#include<iostream>
#include <filesystem>
#include "../processes/processManagement.hpp"
#include "../processes/task.hpp"

namespace fs = std::filesystem;
using namespace std;

int main(int argc, char* argv[]){
    string directory;
    string action;

    cout<<"Enter the directory path: " << endl;
    getline(cin, directory);

    cout<<"Enter the action (Encrypt/Decrypt): "<< endl;
    getline(cin, action);

    try{
        if(fs::exist(directory) && fs::is_directory(directory)) //1- check this dir exist and 2- check is it a directory? not any other format
        {
            ProcessManagement processManagement; //constructor is empty so normal obj creation
            for(const auto &entry : fs::recursive_directory_iterator(directory)) //this iterator method just open files under dir under dir...
            {   
                if(entry.is_regular_file())
                {
                    string filePath = entry.path().string(); //store path as str
                    IO io(filePath);
                    fstream f_stream = move(io.getFileStream());
                    if(f_stream.is_open()){
                        Action taskAction = (action=="ENCRYPT" ? taskAction::ENCRYPT : taskAction::DECRYPT);
                        auto task = make_unique<Task>(move(f_stream), taskAction, filePath);
                        processManagement.submitToQueue(move(task));
                    }
                
                    else {
                        cout<<"Unable to open file : " << filePath;

                    }
                }
        }
        processManagement.executeTasks();
    }
    else{ //if not exist
        cout<<"Invalid directory path : " << endl;
    }
}
catch(const fs::filesystem_error &ex){
    cout<<"Filesystem error: "<<ex.what() << endl;
}