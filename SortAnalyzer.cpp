#include "SortAnalyzer.h"
#include <iomanip> // For formatting output

using namespace std::chrono;

// Constructor/Destructor/Utilities
SortAnalyzer::SortAnalyzer() : head(nullptr) {}

SortAnalyzer::~SortAnalyzer() {
    cleanup();
}

void SortAnalyzer::cleanup() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

void SortAnalyzer::generateList(int N) {
    cleanup(); // Clear any existing list
    if (N <= 0) return;

    // Use random_device and mt19937 for better randomness
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, N * 10);

    for (int i = 0; i < N; ++i) {
        Node* newNode = new Node{distrib(gen), head};
        head = newNode;
    }
}

// ----------------------------------------------------
// Selection Sort Implementation (O(N^2))
// ----------------------------------------------------
void SortAnalyzer::selectionSort() {
    Node* current = head;
    while (current != nullptr) {
        Node* minNode = current;
        Node* runner = current->next;
        
        // Find the minimum node in the unsorted remainder
        while (runner != nullptr) {
            if (runner->data < minNode->data) {
                minNode = runner;
            }
            runner = runner->next;
        }
        
        // Swap the data values (not the links)
        if (minNode != current) {
            int temp = current->data;
            current->data = minNode->data;
            minNode->data = temp;
        }
        
        current = current->next;
    }
}

// ----------------------------------------------------
// Merge Sort Helpers (O(N log N))
// ----------------------------------------------------

// Splits the list into two halves (slow/fast pointer technique)
SortAnalyzer::Node* SortAnalyzer::split(Node* currentHead) {
    if (currentHead == nullptr || currentHead->next == nullptr) {
        return nullptr;
    }
    Node* slow = currentHead;
    Node* fast = currentHead->next;
    
    while (fast != nullptr) {
        fast = fast->next;
        if (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    
    Node* secondHead = slow->next;
    slow->next = nullptr; // Terminate the first half
    return secondHead;
}

// Merges two sorted lists
SortAnalyzer::Node* SortAnalyzer::merge(Node* left, Node* right) {
    Node dummy;
    Node* current = &dummy;
    
    while (left != nullptr && right != nullptr) {
        if (left->data <= right->data) {
            current->next = left;
            left = left->next;
        } else {
            current->next = right;
            right = right->next;
        }
        current = current->next;
    }
    
    // Attach the remaining list
    current->next = (left != nullptr) ? left : right;
    
    return dummy.next;
}

// Recursive function for Merge Sort
SortAnalyzer::Node* SortAnalyzer::mergeSortRecursive(Node* currentHead) {
    if (currentHead == nullptr || currentHead->next == nullptr) {
        return currentHead;
    }
    
    Node* rightHead = split(currentHead);
    
    Node* leftSorted = mergeSortRecursive(currentHead);
    Node* rightSorted = mergeSortRecursive(rightHead);
    
    return merge(leftSorted, rightSorted);
}

// Public wrapper for Merge Sort
void SortAnalyzer::mergeSort() {
    head = mergeSortRecursive(head);
}

// ----------------------------------------------------
// Testing Logic
// ----------------------------------------------------
// ... (omitting existing includes and boilerplate functions) ...

// ----------------------------------------------------
// Testing Logic
// ----------------------------------------------------
// UPDATED FUNCTION SIGNATURE AND BODY
void SortAnalyzer::measureAndRun(int N, std::vector<TestResult>& results) {
    // --- Test Selection Sort ---
    this->generateList(N);
    auto start_sel = std::chrono::high_resolution_clock::now();
    this->selectionSort();
    auto end_sel = std::chrono::high_resolution_clock::now();
    
    auto duration_sel = std::chrono::duration_cast<std::chrono::milliseconds>(end_sel - start_sel);

    // --- Test Merge Sort ---
    this->generateList(N); // Regenerate list to ensure fair comparison
    auto start_merge = std::chrono::high_resolution_clock::now();
    this->mergeSort();
    auto end_merge = std::chrono::high_resolution_clock::now();
    
    auto duration_merge = std::chrono::duration_cast<std::chrono::milliseconds>(end_merge - start_merge);

    // Store results
    TestResult tr;
    tr.N = N;
    tr.selectionTime = duration_sel.count();
    tr.mergeTime = duration_merge.count();
    results.push_back(tr);
    
    // Print current test result
    std::cout << std::left << std::setw(10) << ("N=" + std::to_string(N))
              << std::setw(25) << (std::to_string(duration_sel.count()) + " ms")
              << std::setw(25) << (std::to_string(duration_merge.count()) + " ms") << std::endl;

    this->cleanup(); 
}