#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "          TEST 1: std::vector<int>          " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::vector<int> vec;
        for (int i = 0; i < 5; ++i) {
            vec.push_back(i * 10);
        }
        // vec contains: 0, 10, 20, 30, 40

        std::cout << "Vector contents: 0, 10, 20, 30, 40" << std::endl;

        try {
            std::vector<int>::iterator it = easyfind(vec, 20);
            std::cout << "Found: " << *it << " at index " << std::distance(vec.begin(), it) << std::endl;
            *it = 25; // verify mutable iterator
            std::cout << "Modified value to: " << *it << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }

        try {
            std::cout << "Searching for non-existent value 99:" << std::endl;
            easyfind(vec, 99);
            std::cout << "Found (unexpected!)" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "           TEST 2: std::list<int>           " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::list<int> lst;
        lst.push_back(42);
        lst.push_back(-7);
        lst.push_back(100);
        lst.push_back(42); // duplicate

        std::cout << "List contents: 42, -7, 100, 42" << std::endl;

        try {
            std::list<int>::iterator it = easyfind(lst, -7);
            std::cout << "Found: " << *it << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }

        try {
            std::list<int>::iterator it = easyfind(lst, 42);
            std::cout << "First occurrence found: " << *it << " (index " << std::distance(lst.begin(), it) << ")" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }

        try {
            std::cout << "Searching for 500 in list:" << std::endl;
            easyfind(lst, 500);
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "          TEST 3: std::deque<int>           " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::deque<int> deq;
        deq.push_back(1);
        deq.push_front(2);
        deq.push_back(3);
        // deq: 2, 1, 3

        try {
            std::deque<int>::iterator it = easyfind(deq, 1);
            std::cout << "Found: " << *it << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }

        try {
            std::cout << "Searching for 4 in deque:" << std::endl;
            easyfind(deq, 4);
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "       TEST 4: Const Container Test         " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::vector<int> v;
        v.push_back(7);
        v.push_back(14);
        v.push_back(21);
        const std::vector<int> constVec = v;

        try {
            std::vector<int>::const_iterator it = easyfind(constVec, 14);
            std::cout << "Found in const vector: " << *it << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "       TEST 5: Empty Container Test         " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::vector<int> emptyVec;
        try {
            std::cout << "Searching in empty vector:" << std::endl;
            easyfind(emptyVec, 0);
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    return 0;
}
