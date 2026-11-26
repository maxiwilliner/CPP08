#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <exception>
#include <iterator>

class Span {
private:
    unsigned int _maxSize;
    std::vector<int> _numbers;

public:
    Span();
    Span(unsigned int N);
    Span(const Span& other);
    Span& operator=(const Span& other);
    ~Span();

    void addNumber(int number);

    template <typename InputIterator>
    void addRange(InputIterator first, InputIterator last) {
        if (std::distance(first, last) + _numbers.size() > _maxSize) {
            throw SpanFullException();
        }
        _numbers.insert(_numbers.end(), first, last);
    }

    template <typename InputIterator>
    void addNumber(InputIterator first, InputIterator last) {
        addRange(first, last);
    }

    unsigned int shortestSpan() const;
    unsigned int longestSpan() const;

    unsigned int getMaxSize() const;
    unsigned int getCurrentSize() const;

    class SpanFullException : public std::exception {
    public:
        virtual const char* what() const throw();
    };

    class NoSpanException : public std::exception {
    public:
        virtual const char* what() const throw();
    };
};

#endif
