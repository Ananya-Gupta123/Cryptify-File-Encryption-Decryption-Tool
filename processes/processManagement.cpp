#include "processManagement.hpp"
#include <iostream>
#include <cstring>
#include <sys/wait.h>
#include "../encrypt_decrypt/cryption.hpp"

ProcessManagement::ProcessManagement(){}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task) //pushing pointer pf task to queue
{
    taskQueue.push(std::move(task));
    return true;
}

void ProcessManagement::executeTasks(){
    while(!taskQueue.empty()){
        std::unique_ptr<Task> taskToExecute = std::move(taskQueue.front());  //store unqptr in another pointer
        taskQueue.pop();
        std::cout<<"Executing task: "<< taskToExecute->toString() << std::endl;  //taskToExecute->toString() means ttE pointing to which task, execute toStr method
        executeCryption(taskToExecute->toString());  //applying cryp to string of this task
    }

} 