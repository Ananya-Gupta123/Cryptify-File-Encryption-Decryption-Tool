#ifndef TASK_HPP     //means check if this named file is not defined anywhere else
#define TASK_HPP     //then define the file by this name, so that when include it anywhere, only 1 time include
#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include "../fileHandling/IO.hpp"


enum class Action {   //read about enum class ok:)
    ENCRYPT,
    DECRYPT
};

struct Task {
    string filePath;            //stores- filepath
    fstream task_f_stream;      //file stream
    Action action;      //enc or dec


    //we can create constructor of struct like class
    //note- && used, only a temporary buffer will be created that instantly frees up,its volatile..its value will only b assigned not copied
    //& will make it pass by ref, when we store in it-  its copy will be made..
    
    Task(fstream &&stream , Action act, string file_path)        
    {
        filePath = file_path;
        action = act;
        task_f_stream = std::move(stream);      //move() is used to move ownership of stream
    }
    //another practice to do the same
    //Task(fstream &&stream , Action act, string file_path) : task_f_stream(std::move(stream)) , action(act), filePath(file_path){}
    

    //serialize
    string toString(){
        std::ostringstream oss;
        oss<<filePath<<","<<(action == Action::ENCRYPT ? "ENCRYPT" : "DECRYPT"); //this () shows if action is enc then write enc otherwise dec
        //it convert into str stream- test.txt ENC f_stream --> "test.txt , ENC"
        return oss.str();
    }

    //deserialize
    static Task fromString(const string &taskData){
        istringstream iss(taskData);
        string filePath;
        string actionStr;

        if(std::getline(iss , filePath, ',') && std::getline(iss, actionStr))//put str from iss till , to filepath and after part in actstr
        {
            Action action = (actionStr== "ENCRYPT" ? Action::ENCRYPT : Action::DECRYPT); //store in action
            IO io(filePath);      //what is this??? check
            std::fstream f_stream = std::move(io.getFileStream());
            if(f_stream.is_open()){
                return Task(std::move(f_stream), action, filePath);
            }
            else {
                throw std::runtime_error("Failed to open file: " + filePath);
            }
            
        }
        else {
            throw std::runtime_error("Invalid task data Format "); 
        }

        //53 - move() - to transfer ownership of file stream returned by io.getFileStream() to Task constructor. to avoid copying of file stream obj
    }

};







#endif              //use in end for ifndef and define