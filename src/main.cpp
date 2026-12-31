#include <iostream>
#include <thread>
#include "hft/utils/thread_pool/thread_pool.hpp"

auto dummyFunction(int a, int b,bool sleep)
{
    using namespace std;
    cout << "dummyFunction(" << a << ","<<b<<")\n";
    cout<<"dummyFunction output = "<< a+b<<'\n';
    if(sleep){
        cout<< "dummyFunction sleeping ..." << '\n';
        using namespace chrono_literals;
        this_thread::sleep_for(5s);

    }
    cout<<"dummyFunction done.\n";
}



int main(int ,char** ){
   auto t1 = hft::thread_pool::createAndStartThread(-1, "dummyFunction", dummyFunction, 12,21, false);
   auto t2  = hft::thread_pool::createAndStartThread(1, "dummyFunction2", dummyFunction,15,51,true);
   std::cout<<"main waiting for threads to be done.\n";
   if(t1)
     t1->join();
   if(t2)
      t2 -> join();
   std::cout<<"main exiting. \n";
   return 0;
    

}