#ifndef PROCESSMANAGEMENT_HPP
#define PROCESSMANAGEMENT_HPP

#include "task.hpp"
#include<queue>
#include<memory>
using namespace std;

class ProcessManagement {

    public:
        ProcessManagement();
        bool submitToQueue(unique_ptr<Task> task);
        void executeTasks(); //consume

    private:
        queue<unique_ptr<Task>> taskQueue; //this store uniq pointers of tasks..uniq bec only one can point to memory

};

#endif