#include "Span.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "         TEST 1: Subject Example Test       " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Span sp = Span(5);
        sp.addNumber(6);
        sp.addNumber(3);
        sp.addNumber(17);
        sp.addNumber(9);
        sp.addNumber(11);

        std::cout << "Shortest span: " << sp.shortestSpan() << " (expected: 2)" << std::endl;
        std::cout << "Longest span:  " << sp.longestSpan() << " (expected: 14)" << std::endl;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "      TEST 2: SpanFullException Test        " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Span sp(3);
        sp.addNumber(1);
        sp.addNumber(2);
        sp.addNumber(3);

        try {
            std::cout << "Attempting to add a 4th number to Span(3):" << std::endl;
            sp.addNumber(4);
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "       TEST 3: NoSpanException Test         " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Span emptySpan(5);
        try {
            std::cout << "Calling shortestSpan on empty Span:" << std::endl;
            emptySpan.shortestSpan();
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }

        Span oneElemSpan(5);
        oneElemSpan.addNumber(42);
        try {
            std::cout << "Calling longestSpan on Span with 1 element:" << std::endl;
            oneElemSpan.longestSpan();
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "  TEST 4: Range Insertion (20,000 numbers)   " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        const unsigned int COUNT = 20000;
        Span largeSpan(COUNT);

        std::vector<int> numbers;
        numbers.reserve(COUNT);
        std::srand(static_cast<unsigned int>(std::time(NULL)));
        for (unsigned int i = 0; i < COUNT; ++i) {
            numbers.push_back(std::rand());
        }

        largeSpan.addRange(numbers.begin(), numbers.end());
        std::cout << "Successfully added " << largeSpan.getCurrentSize() << " numbers to Span." << std::endl;
        std::cout << "Shortest span: " << largeSpan.shortestSpan() << std::endl;
        std::cout << "Longest span:  " << largeSpan.longestSpan() << std::endl;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "     TEST 5: Negative Numbers & Limits      " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Span sp(4);
        sp.addNumber(-100);
        sp.addNumber(0);
        sp.addNumber(100);
        sp.addNumber(-95);

        // Elements: -100, -95, 0, 100
        // Shortest span: |-100 - (-95)| = 5
        // Longest span: |100 - (-100)| = 200
        std::cout << "Shortest span: " << sp.shortestSpan() << " (expected: 5)" << std::endl;
        std::cout << "Longest span:  " << sp.longestSpan() << " (expected: 200)" << std::endl;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "    TEST 6: Copy and Assignment Operator    " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Span original(3);
        original.addNumber(10);
        original.addNumber(20);
        original.addNumber(50);

        Span copyConstructed(original);
        Span assigned(1);
        assigned = original;

        std::cout << "Original shortest span:        " << original.shortestSpan() << std::endl;
        std::cout << "CopyConstructed shortest span: " << copyConstructed.shortestSpan() << std::endl;
        std::cout << "Assigned shortest span:        " << assigned.shortestSpan() << std::endl;
    }

    return 0;
}
