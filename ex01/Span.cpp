#include "Span.hpp"
#include <algorithm>
#include <numeric>

Span::Span() : _maxSize(0), _numbers() {}

Span::Span(unsigned int N) : _maxSize(N), _numbers() {
    _numbers.reserve(N);
}

Span::Span(const Span& other) : _maxSize(other._maxSize), _numbers(other._numbers) {}

Span& Span::operator=(const Span& other) {
    if (this != &other) {
        this->_maxSize = other._maxSize;
        this->_numbers = other._numbers;
    }
    return *this;
}

Span::~Span() {}

void Span::addNumber(int number) {
    if (_numbers.size() >= _maxSize) {
        throw Span::SpanFullException();
    }
    _numbers.push_back(number);
}

unsigned int Span::shortestSpan() const {
    if (_numbers.size() <= 1) {
        throw Span::NoSpanException();
    }

    // long long para que la resta entre INT_MAX e INT_MIN no desborde
    std::vector<long long> sorted(_numbers.begin(), _numbers.end());
    std::sort(sorted.begin(), sorted.end());

    // diffs[i] = sorted[i] - sorted[i-1]  (diffs[0] es sorted[0], se ignora)
    std::vector<long long> diffs(sorted.size());
    std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());

    return static_cast<unsigned int>(*std::min_element(diffs.begin() + 1, diffs.end()));
}

unsigned int Span::longestSpan() const {
    if (_numbers.size() <= 1) {
        throw Span::NoSpanException();
    }

    int minVal = *std::min_element(_numbers.begin(), _numbers.end());
    int maxVal = *std::max_element(_numbers.begin(), _numbers.end());

    return static_cast<unsigned int>(
        static_cast<long long>(maxVal) - static_cast<long long>(minVal)
    );
}

unsigned int Span::getMaxSize() const {
    return _maxSize;
}

unsigned int Span::getCurrentSize() const {
    return static_cast<unsigned int>(_numbers.size());
}

const char* Span::SpanFullException::what() const throw() {
    return "Span is full: cannot add more elements.";
}

const char* Span::NoSpanException::what() const throw() {
    return "Cannot compute span: requires at least 2 elements.";
}
