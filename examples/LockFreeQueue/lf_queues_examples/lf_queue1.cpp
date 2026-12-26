#include "hft/utils/thread_pool/thread_pool.hpp"
#include "hft/utils/lock_free_queue/Lock_free_queue.hpp"
#include <thread>


struct MyStruct {
    int arr[3];
};

using namespace hft;

auto consumeFunction(lf_queue::LF_Queue<MyStruct>* lfq) {
    using namespace std::literals::chrono_literals;
    std::this_thread::sleep_for(5s);
    while (lfq ->size())
    {
        const auto d = lfq ->getNextToRead();
        lfq ->updateReadIndex();
        std::cout << "consumeFunction read elem: " << d ->arr[0] << ","
           <<d ->arr[1] << "," << d->arr[2] << "lfq-size: "
           <<lfq->size() << "\n";
        std::this_thread::sleep_for(1s);   
        
    }
    std::cout<<"ConsumeFunction exiting."<<'\n';
}

int main(int,char**){
    lf_queue::LF_Queue<MyStruct> lfq(20);
    auto ct = hft::thread_pool::createAndStartThread(-1, "", consumeFunction,&lfq);
    for (auto  i = 0; i < 50; i++)
    {
        const MyStruct d {i,i*10,i*100};
        *(lfq.getNextToWrite()) =d;
        lfq.updateWriteIndex();

        std::cout<< "main constructed elem: "<< d.arr[0] << ","
        <<d.arr[1] << "," << d.arr[2] << "lfq-size: "<< lfq.size()<<'\n';
        using namespace std::literals::chrono_literals;
        std::this_thread::sleep_for(1s);
        
    }
    ct->join();
    std::cout<<"Main exiting. "<< '\n';
    return 0;
}