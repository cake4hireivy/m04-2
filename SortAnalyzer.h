#ifndef SORTANALYZER_H
#define SORTANALYZER_H

#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <vector> // Added for test results vector

// Structure to hold the time results for easy compilation into a final table
struct TestResult {
    int N;
    long long selectionTime;
    long long mergeTime;
};

class SortAnalyzer {
private:
    struct Node {
        int data;
        Node* next;
    };

    Node* head;
    
    // Merge Sort Helpers
    Node* merge(Node* left, Node* right);
    Node* split(Node* head); 
    Node* mergeSortRecursive(Node* currentHead);

public:
    SortAnalyzer();
    ~SortAnalyzer();
    void generateList(int N);
    void cleanup();

    // Sorting Algorithms
    void selectionSort();
    void mergeSort();

    // UPDATED Testing Function: Now passes results to a vector reference
    void measureAndRun(int N, std::vector<TestResult>& results);
};

#endif // SORTANALYZER_H