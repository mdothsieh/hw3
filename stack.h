#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

// Use inheritance from std::vector (choose public/private) as appropriate
template <typename T>
class Stack : private std::vector<T>  
{
public:
    Stack();
    ~Stack();
    bool empty() const;
    size_t size() const;
    void push(const T& item);
    void pop();  // throws std::underflow_error if empty
    const T& top() const; // throws std::underflow_error if empty
    // Add other members only if necessary
};

template <typename T>
Stack<T>::Stack() : std::vector<T>() {} // base constructor

template <typename T>
Stack<T>::~Stack() {} // destructor

template <typename T>
bool Stack<T>::empty() const {
    return std::vector<T>::empty(); // check if empty
}

template <typename T>
size_t Stack<T>::size() const {
    return std::vector<T>::size(); // get size and have const
}

template <typename T>
void Stack<T>::push(const T& item) {
    this->push_back(item); 
}

template <typename T>
void Stack<T>::pop(){
    if(!this->empty()) {
        this->pop_back();
    }
}

template <typename T>
const T& Stack<T>::top() const {
    return this->back();
}
    
#endif