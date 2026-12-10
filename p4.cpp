#include <iostream>
#include <cstdlib>
#include <exception>
#include <print>
//simple overloading practice
class sensor{
    public:
    int id;
    float reading;
    static int count;
    sensor(int I,float R) : id(I),reading(R) {
        count++;
    }

    ~sensor()
    {
        count--;
    }
    void *operator new(size_t size)
    {
        void* p = ::operator new(size);//global new call
        if(p == nullptr)
        {
            throw("Allocation error");
        }
        return p;
    }
    void operator delete(void* p) noexcept {
        ::operator delete(p); 
    }
};


int sensor::count = 0;
int main(){
   try{
        sensor* S = new sensor(5,1.24);
        std::println(" count : {}, {} is id and {} is reading",sensor::count,S->id,S->reading);
        delete(S);
        std::println(" count : {}",sensor::count);
   }
   catch(const std::bad_alloc&)
   {
        std::cout<<"allocation failed\n";
   }

   return 0;
}