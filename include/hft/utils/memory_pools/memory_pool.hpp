#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include<vector>
#include <utility>
#include "hft/utils/assertions/asserts_helpers.hpp"


namespace hft::memory_pool {
   template<typename T> 
   class MemPool final {
     private:
        struct Obj_block {
           
            bool is_free;    // checks whether the memory block is free 
            alignas(T) std::byte storage[sizeof(T)]; // create a block of memory with address size of T
        }; // structure to actually create an object memory pool in memory

        std::vector<Obj_block> resource;  // create a vector of memory as memory resource 

        size_t next_free_index = 0; // index to check the next free memory block 
      
     public:
      explicit MemPool (size_t no_elements) : resource(no_elements) // pre-allocation of vector storage
      {
            if (no_elements == 0 ) [[unlikely]] // hints at the compiler that this memory pool cannot be zero
            {
               hft::assertions::FATAL("Memory pool capacity cannot be zero");
               
            }
             for(auto& block:resource)
             {
               block.is_free = true;
               
             }
      }

        MemPool () = delete; //  disable default constructor
        MemPool(const MemPool&) = delete; // disable copy constructor
        MemPool(MemPool&&) = delete; // disable move constructor 
        MemPool& operator=(const MemPool&) = delete; //  delete copy assignment operator 
        MemPool& operator=(MemPool&&) = delete; // delete move assignment operator
      ~MemPool()noexcept {
         for (auto& block : resource) {
             if (!block.is_free)
             {
               T*ptr = std::launder(
                  reinterpret_cast<T*>(block.storage)
               );
               std::destroy_at(ptr);
               
             }
         
         }
      }   

      template<typename... Args>
      T* allocate (Args&&... args) 
      {
           if (next_free_index >= resource.size()) [[unlikely]]
           {
               hft::assertions::FATAL("Memory pool exhausted");
            
           }
           auto& obj_block = resource[next_free_index];

           if (!obj_block.is_free) [[unlikely]]
           {
               hft::assertions::FATAL("Expected free object block");
            
           }
           
           T* ret = new (obj_block.storage) T(std::forward<Args>(args)...); 

           obj_block.is_free = false;
           
           
           updateNextFreeIndex(); // function to update the next free memory object
           
           return ret;
      }

      void deallocate(T* ptr) noexcept
      {

        if (ptr == nullptr) [[unlikely]]
        {
             hft::assertions::FATAL("Cannot deallocate nullptr");
        }

        for (size_t i = 0; i < resource.size(); ++i) 
        {

           auto& block = resource[i];

           if (static_cast<void*>(block.storage) ==
              static_cast<void*>(ptr)) 
            {

              // Detect double deallocation.
              if (block.is_free) [[unlikely]]
              {
                 hft::assertions::FATAL("Double deallocation detected");
              }

              // Destroy the object.
              std::destroy_at(ptr);

              // Make the block available.
              block.is_free = true;

              // Restore the free index if the pool was exhausted.
             if (next_free_index == resource.size()) 
             {
                 next_free_index = i;
             }

             return;
           }
      }

         // No matching block was found.
         hft::assertions::FATAL("Pointer does not belong to this memory pool");
      }

        

        

        private:
           void updateNextFreeIndex() noexcept
            {

                  const size_t capacity = resource.size();

                  for (size_t i = 1; i <= capacity; ++i) 
                  {

                   const size_t index = (next_free_index + i) % capacity;

                   if (resource[index].is_free)
                    {
                        next_free_index = index;
                        return;
                    }
                  }

                  // No available blocks.
                  next_free_index = capacity;
            }
           


   };



}
 


