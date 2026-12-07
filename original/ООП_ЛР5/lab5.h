#ifndef LAB5_H
#define LAB5_H

#include <iostream>
#include <ostream>
#include <cstddef> 
#include <cstdlib>

enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

class DATE {
private:
    unsigned dd;  
    month mm;      
    unsigned yy;   

public:
    DATE(unsigned dd, month mm, unsigned yy);   
    DATE();                                    
    void Print(char smb);             
    unsigned Valid(unsigned dd, month mm, unsigned yy);  

    // Перегрузка
    void Print();                    
    void Print(const char* format);   

    bool operator==(const DATE& other) const;  
    friend std::ostream& operator<<(std::ostream& os, const DATE& d);

    // Перегрузка new и delete
    void* operator new(size_t size);
    void operator delete(void* p);

};

// Проверка перегрузки функций
int func(int a, int b);
int func(int a);
int func(float a, float b);

#endif
