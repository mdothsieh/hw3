#ifndef HEAP_H
#define HEAP_H
#include <functional>
#include <stdexcept>
#include <vector>

template <typename T, typename PComparator = std::less<T> >
class Heap
{
public:
  /**
   * @brief Construct a new Heap object
   * 
   * @param m ary-ness of heap tree (default to 2)
   * @param c binary predicate function/functor that takes two items
   *          as an argument and returns a bool if the first argument has
   *          priority over the second.
   */
  Heap(int m=2, PComparator c = PComparator());

  /**
  * @brief Destroy the Heap object
  * 
  */
  ~Heap();

  /**
   * @brief Push an item to the heap
   * 
   * @param item item to heap
   */
  void push(const T& item);

  /**
   * @brief Returns the top (priority) item
   * 
   * @return T const& top priority item
   * @throw std::underflow_error if the heap is empty
   */
  T const & top() const;

  /**
   * @brief Remove the top priority item
   * 
   * @throw std::underflow_error if the heap is empty
   */
  void pop();

  /// returns true if the heap is empty

  /**
   * @brief Returns true if the heap is empty
   * 
   */
  bool empty() const;

    /**
   * @brief Returns size of the heap
   * 
   */
  size_t size() const;

private:
  /// Add whatever helper functions and data members you need below
  std::vector<T> data; //vector to store heap items
  int numChildren; 
  PComparator compare; //comparator function
  void trickleUp(int index);
  void heapifyDown(int index);
  int parent(int index) const;
  int firstChild(int index) const;


};

// Add implementation of member functions here
template <typename T, typename PComparator>
Heap<T,PComparator>::Heap(int m, PComparator c) : data(), numChildren(m), compare(c){} // constructor

template <typename T, typename PComparator>
Heap<T,PComparator>::~Heap() {} // destructor

template <typename T, typename PComparator>
bool Heap<T,PComparator>::empty() const {
  return data.size() == 0; //empty check
}

template <typename T, typename PComparator>
size_t Heap<T,PComparator>::size() const {
  return data.size(); 
}

template<typename T, typename PComparator>
int Heap<T,PComparator>::parent(int index) const {
  return (index-1)/numChildren;
}

template <typename T, typename PComparator>
int Heap<T,PComparator>::firstChild(int index) const {
  return (index * numChildren) + 1;
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::trickleUp(int index) {
  while (index>0){
    int parentIndex = parent(index);
    bool swap = compare(data[index], data[parentIndex]);// check if parent needs to be swapped

    if(swap){
      T temp = data[index];
      data[index] = data[parentIndex];
      data[parentIndex] = temp;
      index = parentIndex; // successful swap and move up 
    }
    else {
      break; // already in correct position
    }
  }
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::heapifyDown(int index) {
  while(true){
    int firstChildIndex = (index * numChildren) + 1;
    if(firstChildIndex >= static_cast<int>(data.size())) {
      break; // no children
    }

    //find the highest priority child
    int bestChildIndex = firstChildIndex;
    int lastChildIndex = firstChildIndex + numChildren;
    if (lastChildIndex > static_cast<int>(data.size())) {
      lastChildIndex = data.size();
    }

    //loop to find best child
    for(int i = firstChildIndex + 1; i < lastChildIndex; i++) {
      if(compare(data[i], data[bestChildIndex])) {// check if current has higher priority 
        bestChildIndex = i;
      }
    }

    //check if need to swap with best child
    bool swap = compare(data[bestChildIndex], data[index]);
    if(swap) {
      T temp = data[index];
      data[index] = data[bestChildIndex];
      data[bestChildIndex] = temp;
      index = bestChildIndex; // move down to best child
    }
    else {
      break; // already in correct position
    }
  }
}


template <typename T, typename PComparator>
void Heap<T,PComparator>::push(const T& item) {
  data.push_back(item); 
  trickleUp(data.size() - 1); //recursive call
}
  

// We will start top() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
T const & Heap<T,PComparator>::top() const
{
  // Here we use exceptions to handle the case of trying
  // to access the top element of an empty heap
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::underflow_error("Heap is empty");

  }
  // If we get here we know the heap has at least 1 item
  // Add code to return the top element
  return data[0];
}


// We will start pop() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
void Heap<T,PComparator>::pop()
{
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::underflow_error("Heap is empty");
  }
  data[0] = data.back(); //move last to top
  data.pop_back(); //remove last
  if(!empty()) {
    heapifyDown(0); //recursive call
  }
}



#endif

