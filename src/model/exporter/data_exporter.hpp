#ifndef DATA_EXPORTER_HPP_
#define DATA_EXPORTER_HPP_


#include <fstream>
#include <string>
#include <vector>

#include "types.hpp" 


class DataExporter {
protected:
    std::ofstream outFile; // Файл, с которым будут работать наследники

public:
    // Конструктор открывает файл
    DataExporter(const std::string& filename) 
    {
        outFile.open(filename);
    }

    // Чисто виртуальная функция делает класс абстрактным
    virtual void write(double time, const MatrixD& grid) = 0;

    // Виртуальный деструктор обязателен для абстрактных классов!
    virtual ~DataExporter() 
    {
        if (outFile.is_open()) 
        {
            outFile.close();
        }
    }
};


#endif