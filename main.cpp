#include <iostream>
#include <string>

using namespace std;

const int MAX_TASKS = 100;
const int MAX_TOPICS = 50;
const int MAX_HISTORY = 100;

class Task {
public:
    string name;     
    string course;   
    int daysLeft;    
};

class Action {
public:
    string type;     
    Task task;       
};
