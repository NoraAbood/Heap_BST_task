#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

class MinHeap {
private:
vector<Task> heap;
map<string, int> categoryCount;
void heapifyUp(int index) {
    if (index == 0) return;

    int parent=(index - 1) / 2;
    if (heap[index].duration < heap[parent].duration) {
        swap(heap[index], heap[parent]);
        heapifyUp(parent);
    }
}
void heapifyDown(int index) {
    int smallest=index;
    int left=2 * index + 1;
    int right=2 * index + 2;

    if (left < heap.size() && heap[left].duration < heap[smallest].duration)
        smallest=left;
    if (right < heap.size() && heap[right].duration < heap[smallest].duration)
        smallest=right;

    if (smallest != index) {
        swap(heap[index], heap[smallest]);
        heapifyDown(smallest);
    }
}

public:
MinHeap() {}
void insertCompletedTask(Task task) {
    heap.push_back(task);
    heapifyUp(heap.size() - 1);

    categoryCount[task.category]++;
}

vector<Task> displayCompletedTasks() {
    vector<Task> sortedTasks=heap;
    sort(sortedTasks.begin(), sortedTasks.end(),
            [](const Task& a, const Task& b) { return a.duration < b.duration; });
    return sortedTasks;
}

map<string, int> getCategoryReport() {
    return categoryCount;
}

bool isEmpty() {
    return heap.empty();
}

void clear() {
    heap.clear();
    categoryCount.clear();
}
};
#endif