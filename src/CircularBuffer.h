#pragma once
#include "vector"

template <typename T>
class CircularBuffer
{
private:
    int index;

    std::vector<T> data;
public:
    CircularBuffer(int size);
    std::vector<T> GetLatest(int n=1);
    void Add(T val);
};

template <typename T>
CircularBuffer<T>::CircularBuffer(int size)
{
    data = std::vector<T>(size);
    index = 0;

    for(int i=0; i<size;i++)
        Add(T());
}

template <typename T>
void CircularBuffer<T>::Add(T val)
{
    data[index] = val;
    index++;
    if(index == data.size())
        index = 0;
}

template <typename T>
std::vector<T> CircularBuffer<T>::GetLatest(int amount)
{
    if(amount > data.size())
        logger.FatalError("getting more elements than contained in circular buffer!");

    std::vector<T> result = std::vector<T>();
    int i = index;
    for(int counter = 0; counter<amount; counter++)
    {

        i--;
        if(i<0)
            i = data.size()-1;

        result.push_back(data[i]);
    }

    return result;
}