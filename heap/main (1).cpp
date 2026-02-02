#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "BST.h"
#include "heap.h"

using namespace std;

string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    return (start == string::npos) ? "" : str.substr(start, end - start + 1);
}

void toLowerCase(string& str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
}

void displayMenu() {
    cout<<"\n========== Task Manager ==========\n";
    cout<<"1. Insert a task\n";
    cout<<"2. Display all tasks\n";
    cout<<"3. Search for a task by duration\n";
    cout<<"4. Remove tasks by duration\n";
    cout<<"5. Display tasks with duration >= value\n";
    cout<<"6. Display tasks with duration <= value\n";
    cout<<"7. Mark a task as completed\n";
    cout<<"8. Display all completed tasks and category report\n";
    cout<<"9. Remove tasks by duration and descriptipn \n";
    cout<<"======================================\n";
    cout<<"Enter your choice (1-9): ";
}

int main() {
    BST taskBST;
    MinHeap completedHeap;
    ifstream inputFile("tasks");
    if (!inputFile) {
        cout<<"Cannot open tasks.txt file!"<<endl;
        return 1;
    }
    int taskCount;
    inputFile >> taskCount;
    inputFile.ignore();
    cout<<"Reading "<<taskCount<<" tasks from file...\n";
    for (int i = 0; i < taskCount; i++) {
        string desc, durStr, cat;
        getline(inputFile, desc);
        getline(inputFile, durStr);
        getline(inputFile, cat);

        desc = trim(desc);
        cat = trim(cat);
        int duration = stoi(trim(durStr));
        taskBST.insertTask(desc, duration, cat);
        cout<<"Added: "<<desc<<" ("<<duration<<" mins , "<<cat<<")\n";
    }

    inputFile.close();
    cout<<"\nAll tasks loaded successfully!\n";
    int choice;
    do {
        displayMenu();
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1: {
                string desc, cat;
                int dur;

                cout<<"Enter task description: ";
                getline(cin, desc);
                cout<<"Enter duration (minutes): ";
                cin >> dur;
                cin.ignore();
                cout<<"Enter category: ";
                getline(cin, cat);
                taskBST.insertTask(desc, dur, cat);
                cout<<"Task added successfully\n";
                break;
            }

            case 2: {
                vector<Task> tasks = taskBST.displayAll();
                cout<<"\n=== All Tasks (sorted by duration) ===\n";
                for (const auto& task : tasks) {
                    cout<<"["<<task.description<<", "<<task.duration
                        <<" mins, "<<task.category<<"]\n";
                }
                cout<<"Total: "<<tasks.size()<<" tasks\n";
                break;
            }

            case 3: {
                int dur;
                cout<<"Enter duration to search: ";
                cin >> dur;

                vector<Task> tasks = taskBST.searchTasks(dur);
                cout<<"\n=== Tasks with duration "<<dur<<" ===\n";
                if (tasks.empty()) {
                    cout<<"No tasks found\n";
                } else {
                    for (const auto& task : tasks) {
                        cout<<"["<<task.description<<" , "<<task.duration
                            <<" mins, "<<task.category<<"]\n";
                    }
                    cout<<"Found: "<<tasks.size()<<" tasks\n";
                }
                break;
            }

            case 4: {
                int dur;
                cout<<"Enter duration to remove: ";
                cin >> dur;

                int removed = taskBST.removeTasks(dur);
                cout<<"\nRemoved "<<removed<<" tasks with duration "<<dur<<endl;
                break;
            }

            case 5: {
                int dur;
                cout<<"Enter minimum duration: ";
                cin >> dur;

                vector<Task> tasks = taskBST.displayMoreThan(dur);
                cout<<"\n=== Tasks with duration >= "<<dur<<" ===\n";
                if (tasks.empty()) {
                    cout<<"No tasks found.\n";
                } else {
                    for (const auto& task : tasks) {
                        cout<<"["<<task.description<<" , "<<task.duration
                            <<" mins, "<<task.category<<"]\n";
                    }
                    cout<<"Found: "<<tasks.size()<<" tasks\n";
                }
                break;
            }
            case 6: {
                int dur;
                cout<<"Enter maximum duration : ";
                cin >> dur;

                vector<Task> tasks = taskBST.displayLessThan(dur);
                cout<<"\n=== Tasks with duration <= "<<dur<<" ===\n";
                if (tasks.empty()) {
                    cout<<"No tasks found.\n";
                } else {
                    for (const auto& task : tasks) {
                        cout<<"["<<task.description<<" , "<<task.duration
                            <<" mins , "<<task.category<<"]\n";
                    }
                    cout<<"Found: "<<tasks.size()<<" tasks\n";
                }
                break;
            }
            case 7: {
                int dur;
                string desc;

                cout<<"Enter task duration: ";
                cin >> dur;
                cin.ignore();
                cout<<"Enter partial task description: ";
                getline(cin, desc);
                Task* taskPtr = taskBST.findTaskByPartialDesc(dur, desc);
                if (taskPtr) {
                    cout<<"\nFound task : ["<<taskPtr->description<<" , "
                        <<taskPtr->duration<<" mins , "<<taskPtr->category<<"]\n";

                    taskBST.removeTasks(dur);

                    completedHeap.insertCompletedTask(*taskPtr);
                    cout<<"Task marked as completed and moved to completed tasks\n";

                    delete taskPtr;
                } else {
                    cout<<"No task found matching the criteria\n";
                }
                break;
            }
            case 8: {
                vector<Task> completed = completedHeap.displayCompletedTasks();
                map<string, int> report = completedHeap.getCategoryReport();
                cout<<"\n=== Completed Tasks (sorted by duration) ===\n";
                if (completed.empty()) {
                    cout<<"No completed tasks yet\n";
                } else {
                    for (const auto& task : completed) {
                        cout<<"["<<task.description<<", "<<task.duration
                            <<" mins, "<<task.category<<"]\n";
                    }
                    cout<<"Total completed: "<<completed.size()<<" tasks\n";
                }
                cout<<"\n=== Category Report ===\n";
                for (const auto& entry : report) {
                    cout<<entry.first<<" = "<<entry.second<<endl;
                }
                break;
            }

            case 9: {
                int dur;
                string desc, cat;

                cout << "Enter task duration: ";
                cin >> dur;
                cin.ignore();
                cout << "Enter task description: ";
                getline(cin, desc);
                cout << "Enter task category (optional, press Enter to skip): ";
                getline(cin, cat);

                // First show tasks with this duration
                vector<Task> tasks = taskBST.searchTasks(dur);
                if (tasks.empty()) {
                    cout << "No tasks found with duration " << dur << endl;
                    break;
                }

                cout << "\n=== Tasks with duration " << dur << " ===\n";
                for (size_t i = 0; i < tasks.size(); i++) {
                    cout << i+1 << ". [" << tasks[i].description << ", "
                         << tasks[i].duration << " mins, " << tasks[i].category << "]\n";
                }

                cout << "\nEnter task number to remove (or 0 to cancel): ";
                int taskNum;
                cin >> taskNum;

                if (taskNum > 0 && taskNum <= tasks.size()) {
                    if (taskBST.removeSpecificTask(tasks[taskNum-1])) {
                        cout << "Task removed successfully!\n";
                    } else {
                        cout << "Failed to remove task.\n";
                    }
                } else if (taskNum != 0) {
                    cout << "Invalid task number.\n";
                }
                break;
            }
            default:
                cout<<"Invalid choice! Please enter 1-9\n";
                break;
        }

    } while (choice != 9);

}