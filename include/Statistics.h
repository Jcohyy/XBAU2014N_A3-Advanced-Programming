#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <map>

template<typename T>
class Statistics{
public:
    static T highest(const std::vector<T>& values);
    static T lowest(const std::vector<T>& values);
    static double average(const std::vector<T>& values);
    static double standardDeviation(const std::vector<T>& values);
    static std::map<T,int> frequency(const std::vector<T>& values);
};

//implementation
template<typename T>
T Statistics<T>::highest(const std::vector<T>& values){
    T highest = values.at(0);

    for(size_t i = 1; i < values.size(); i++){
        if(values.at(i) > highest)
            highest = values.at(i);
    }
    return highest;
}

template<typename T>
T Statistics<T>::lowest(const std::vector<T>& values){
    T lowestValue = values.at(0);

    for (const T& value : values){
        if (value < lowestValue)
            lowestValue = value;
    }
    return lowestValue;
}

template<typename T>
double Statistics<T>::average(const std::vector<T>& values){
    double total = 0;

    for (const T& value : values){
        total += value;
    }
    return total / values.size();
}

template<typename T>
double Statistics<T>::standardDeviation(const std::vector<T>& values){
    double mean = average(values);
    double sumSquaredDifference = 0;

    for (const T& value : values){
        sumSquaredDifference += pow(value-mean, 2);
    }
    return sqrt(sumSquaredDifference / values.size());
}

template<typename T>
std::map<T,int> Statistics<T>::frequency(const std::vector<T>& values){
    std::map<T,int> count;

    for(const T& value : values){
        count[value]++;
    }
    return count;
}
