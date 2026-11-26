#include "MutantStack.hpp"
#include <iostream>
#include <list>
#include <string>

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "     TEST 1: Subject Test with MutantStack  " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        MutantStack<int> mstack;
        mstack.push(5);
        mstack.push(17);

        std::cout << "Top element:  " << mstack.top() << std::endl;
        mstack.pop();
        std::cout << "Size after pop: " << mstack.size() << std::endl;

        mstack.push(3);
        mstack.push(5);
        mstack.push(737);
        //[...]
        mstack.push(0);

        MutantStack<int>::iterator it = mstack.begin();
        MutantStack<int>::iterator ite = mstack.end();

        ++it;
        --it;
        std::cout << "Elements in MutantStack:" << std::endl;
        while (it != ite) {
            std::cout << *it << std::endl;
            ++it;
        }
        std::stack<int> s(mstack);
        std::cout << "Successfully copied MutantStack to std::stack, size: " << s.size() << std::endl;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "       TEST 2: Equivalent Test with std::list" << std::endl;
    std::cout << "============================================" << std::endl;
    {
        std::list<int> mlist;
        mlist.push_back(5);
        mlist.push_back(17);

        std::cout << "Top element:  " << mlist.back() << std::endl;
        mlist.pop_back();
        std::cout << "Size after pop: " << mlist.size() << std::endl;

        mlist.push_back(3);
        mlist.push_back(5);
        mlist.push_back(737);
        //[...]
        mlist.push_back(0);

        std::list<int>::iterator it = mlist.begin();
        std::list<int>::iterator ite = mlist.end();

        ++it;
        --it;
        std::cout << "Elements in std::list:" << std::endl;
        while (it != ite) {
            std::cout << *it << std::endl;
            ++it;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "      TEST 3: Reverse Iterators (rbegin)    " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        MutantStack<int> mstack;
        for (int i = 1; i <= 5; ++i) {
            mstack.push(i * 10);
        }
        // Stack elements from bottom to top: 10, 20, 30, 40, 50

        std::cout << "Iterating in reverse (from top to bottom):" << std::endl;
        for (MutantStack<int>::reverse_iterator rit = mstack.rbegin(); rit != mstack.rend(); ++rit) {
            std::cout << *rit << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "     TEST 4: Const Iterator Iteration       " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        MutantStack<std::string> strStack;
        strStack.push("Hello");
        strStack.push("42");
        strStack.push("World");

        const MutantStack<std::string> constStack = strStack;
        std::cout << "Const iteration:" << std::endl;
        for (MutantStack<std::string>::const_iterator cit = constStack.begin(); cit != constStack.end(); ++cit) {
            std::cout << *cit << std::endl;
        }
    }

    return 0;
}
