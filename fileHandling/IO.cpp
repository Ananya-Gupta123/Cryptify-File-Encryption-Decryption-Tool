#include "IO.hpp"
#include <fstream>


//from class IO, define constructor here-
IO :: IO(const string &file_path){
    file_stream.open(file_path, ios::in | ios::out | ios::binary);   
    //open func opens this path
    //open() will read path and store in file_stream variable
    //in,out - for read and write


    //check if not opened, pass msg-
    if(!file_stream.is_open()){
        cout<<"Unable to open file :  " <<"'"<< file_path << "'" << endl;
    }

}

fstream IO :: getFileStream(){
    return std::move(file_stream);      //move define----
    
}


//destructor - when obj go out of scope, close this file path
IO:: ~IO(){
    if(file_stream.is_open()){
        file_stream.close();
    }
}