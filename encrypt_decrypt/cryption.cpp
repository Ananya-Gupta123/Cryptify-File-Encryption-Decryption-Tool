#include "cryption.hpp"
#include "../processes/task.hpp" //task file bec task will be deserialized and fetch file path and execute enc, dec
#include "../fileHandling/readEnvironment.cpp"

int executeCryption(const std::string &taskData){

    //deserialize task
    Task task = Task::fromString(taskData);
    ReadEnv env;

    std::string envKey = env.getenv();
    int key = std::stoi(envKey);

    if(task.action == Action::ENCRYPT){
        char ch;
        while(task.task_f_stream.get(ch)) //get one by one char until get it
        {
            ch = (ch + key)%256;           //just adding char ascii and key then % by 256, get ans (0-255)
            task.task_f_stream.seekp(-1, std::ios::cur); // seekp - seek pointer :- pointer go to next,-1 means one before and assign it curr char7 (dont get into next char, be in same place)
            task.task_f_stream.put(ch);     // put encrypted char at that same place
        }
        task.task_f_stream.close();
    }
    else {
        char ch;
        while(task.task_f_stream.get(ch)){
            ch = (ch - key + 256)%256;
            task.task_f_stream.seekp(-1,std::ios::cur); 
            task.task_f_stream.put(ch); 
        }
        task.task_f_stream.close();
    }
    return 0;
}

