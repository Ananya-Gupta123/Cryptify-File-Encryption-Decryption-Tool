//header file is created to define classes and its functions that are implemented in its cpp file

#ifndef IO_HPP
#define IO_HPP

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class IO {
    public:
        //constructor
        IO(const string &file_path);     //const used- whatever file path is given can't changed
        // & is used- changes will be done on everywhere


    
        //destructor
        ~IO();

        //func that return fstream value that will be stored in variable below
        fstream getFileStream();

    private:
        fstream file_stream;

};

#endif