#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Task {
public:
    string description;
    int duration;
    string category;

    Task() : duration(0) {}
    Task(string desc, int dur, string cat) : description(desc), duration(dur), category(cat) {}

    bool operator==(const Task& other) const {
        return description == other.description &&
               duration == other.duration &&
               category == other.category;
    }
};

class Node {
public:
    Task task;
    Node* left;
    Node* right;

    Node(Task t) : task(t), left(nullptr), right(nullptr) {}
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, Task task) {
        if (!node) return new Node(task);

        if (task.duration <= node->task.duration)
            node->left = insert(node->left, task);
        else
            node->right = insert(node->right, task);

        return node;
    }

    void inOrder(Node* node, vector<Task>& tasks) {
        if (!node) return;
        inOrder(node->left, tasks);
        tasks.push_back(node->task);
        inOrder(node->right, tasks);
    }

    Node* search(Node* node, int duration, vector<Task>& results) {
        if (!node) return node;

        search(node->left, duration, results);
        if (node->task.duration == duration)
            results.push_back(node->task);
        search(node->right, duration, results);

        return node;
    }

    Node* removeAllByDuration(Node* node, int duration, int& count) {
        if (!node) return nullptr;

        node->left = removeAllByDuration(node->left, duration, count);
        node->right = removeAllByDuration(node->right, duration, count);

        if (node->task.duration == duration) {
            count++;
            Node* temp;

            if (!node->left) {
                temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                temp = node->left;
                delete node;
                return temp;
            } else {
                Node* successor = findMin(node->right);
                node->task = successor->task;
                node->right = removeAllByDuration(node->right, successor->task.duration, count);
            }
        }
        return node;
    }

    Node* removeSpecificTask(Node* node, Task targetTask, bool& found) {
        if (!node) return nullptr;

        node->left = removeSpecificTask(node->left, targetTask, found);
        node->right = removeSpecificTask(node->right, targetTask, found);

        if (node->task.duration == targetTask.duration &&
            node->task.description == targetTask.description &&
            node->task.category == targetTask.category) {
            found = true;

            Node* temp;
            if (!node->left) {
                temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                temp = node->left;
                delete node;
                return temp;
            } else {
                Node* successor = findMin(node->right);
                node->task = successor->task;
                node->right = removeSpecificTask(node->right, successor->task, found);
            }
        }
        return node;
    }

    Node* findMin(Node* node) {
        while (node && node->left)
            node = node->left;
        return node;
    }

    void displayMore(Node* node, int duration, vector<Task>& results) {
        if (!node) return;

        displayMore(node->left, duration, results);
        if (node->task.duration >= duration)
            results.push_back(node->task);
        displayMore(node->right, duration, results);
    }

    void displayLess(Node* node, int duration, vector<Task>& results) {
        if (!node) return;

        displayLess(node->left, duration, results);
        if (node->task.duration <= duration)
            results.push_back(node->task);
        displayLess(node->right, duration, results);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        clear(root);
    }

    void insertTask(string desc, int dur, string cat) {
        Task task(desc, dur, cat);
        root = insert(root, task);
    }

    vector<Task> displayAll() {
        vector<Task> tasks;
        inOrder(root, tasks);
        return tasks;
    }

    vector<Task> searchTasks(int duration) {
        vector<Task> results;
        search(root, duration, results);
        return results;
    }

    int removeAllTasksByDuration(int duration) {
        int count = 0;
        root = removeAllByDuration(root, duration, count);
        return count;
    }

    bool removeSpecificTask(Task targetTask) {
        bool found = false;
        root = removeSpecificTask(root, targetTask, found);
        return found;
    }

    bool removeTaskByPartialDesc(int duration, string partialDesc, string category = "") {
        vector<Task> tasks = searchTasks(duration);
        transform(partialDesc.begin(), partialDesc.end(), partialDesc.begin(), ::tolower);

        for (auto& task : tasks) {
            string desc = task.description;
            transform(desc.begin(), desc.end(), desc.begin(), ::tolower);

            // If category is provided, check it too
            bool categoryMatches = category.empty() || task.category == category;

            if (desc.find(partialDesc) != string::npos && categoryMatches) {
                return removeSpecificTask(task);
            }
        }
        return false;
    }

    vector<Task> displayMoreThan(int duration) {
        vector<Task> results;
        displayMore(root, duration, results);
        return results;
    }

    vector<Task> displayLessThan(int duration) {
        vector<Task> results;
        displayLess(root, duration, results);
        return results;
    }

    Task* findTaskByPartialDesc(int duration, string partialDesc) {
        vector<Task> tasks = searchTasks(duration);
        transform(partialDesc.begin(), partialDesc.end(), partialDesc.begin(), ::tolower);

        for (auto& task : tasks) {
            string desc = task.description;
            transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
            if (desc.find(partialDesc) != string::npos) {
                return new Task(task.description, task.duration, task.category);
            }
        }
        return nullptr;
    }
};
#endif