//use a key to encrypt and decrypt, only you have it


#include<iostream>
#include<string>
#include<fstream>
#include "IO.hpp"   //hpp file is imported in multiple files, then also only one time it will be imported, which is good practice..
//other feature- we can directly call the functions of hpp class and use it, dont need of its cpp file

#include<sstream>  //string stream



class ReadEnv {

    public:

    /*About this function-
    1- create string takes data from .env file
    2- make a io obj and pass file path
    3- store the fstream that is returned by func getFileStream()
    4- make a buffer by ss
    5- read fstream in buffer
    6- convert in str to read and return
*/
        string getenv(){
            string env_path = ".env";         //ques is- why ../ not used to get out of current folder and only file name is given
            IO io(env_path);
            fstream f_stream = io.getFileStream();   //got fstream
            stringstream buffer;                       //create a buffer
            buffer << f_stream.rdbuf();                 //rdbuf() - read buffer, so buffer read this f_stream
            string content = buffer.str();              //convert that buffer to string to read
            return content;
        }

};
