#pragma once

#include <atomic>
#include <cstddef>
#include <cstring>
#include <memory>
#include <cstring>
#include <fstream>
#include <cstdio>
#include <string>
#include <thread>


#include "hft/utils/assertions/asserts_helpers.hpp"
#include "hft/utils/lock_free_queue/Lock_free_queue.hpp"
#include "hft/utils/thread_pool/thread_pool.hpp"


namespace hft::logging {
     constexpr size_t LOG_QUEUE_SIZE = static_cast<const size_t>(8 * 1024 *1024);
     enum class LogType : int8_t {
        CHAR = 0,
        INTEGER = 1,
        LONG_INTEGER = 2,
        LONG_LONG_INTEGER = 3,
        UNSIGNED_INTEGER = 4,
        UNSIGNED_LONG_INTEGER = 5,
        UNSIGNED_LONG_LONG_INTEGER =6,
        FLOAT = 7,
        DOUBLE = 8,
      };

      struct LogElement {
        LogType type_ = LogType::CHAR;
        union  {
            char c;
            int i;
            long l;
            long long ll;
            unsigned u;
            unsigned long ul;
            unsigned long long ull;
            float f;
            double d;
        } u_;
        
      };

      class Logger final {
           private:
                const std::string file_name_;
                std::ofstream file_;
                hft::lf_queue::LF_Queue<LogElement>queue;
                std::atomic<bool> running_ = {true};
               std::unique_ptr<std::thread>logger_thread_;
           public:
                auto flushQueue() noexcept {
                    while (running_) {
                         for(auto next = queue.getNextToRead();queue.size()&&next; next = queue.getNextToRead()){
                            switch (next ->type_) {
                                  case hft::logging::LogType::CHAR:
                                       file_ << next ->u_.c;
                                       break;
                                  case hft::logging::LogType::INTEGER:
                                       file_ << next ->u_.i;
                                       break;
                                  case hft::logging::LogType::LONG_INTEGER:
                                      file_ << next ->u_.l;
                                       break;
                                  case hft::logging::LogType::LONG_LONG_INTEGER:
                                       file_ << next ->u_.ll;
                                       break;
                                  case hft::logging::LogType::UNSIGNED_INTEGER:
                                       file_ << next ->u_.u;
                                       break;
                                  case hft::logging::LogType::UNSIGNED_LONG_INTEGER:
                                       file_ << next ->u_.ul;
                                       break;
                                  case hft::logging::LogType::UNSIGNED_LONG_LONG_INTEGER:
                                       file_ << next ->u_.ull;
                                       break;
                                  case hft::logging::LogType::FLOAT:
                                       file_ << next ->u_.f;
                                       break;
                                  case hft::logging::LogType::DOUBLE:
                                       file_ << next -> u_.d;
                                       break;     
                            
                            }
                            queue.updateReadIndex();
                            next = queue.getNextToRead();
                         }
                         using namespace std::literals::chrono_literals;
                         std::this_thread::sleep_for(1ms);
                    
                    }
                }


                explicit Logger(const std::string& file_name) : file_name_(file_name),queue(LOG_QUEUE_SIZE){
                    file_.open(file_name);
                    hft::assertions::hft_assert(file_.is_open(), "Could not open log file: " + file_name);
                    logger_thread_ = hft::thread_pool::createAndStartThread(-1,"common/Logger",[this](){flushQueue();});
                    hft::assertions::hft_assert(logger_thread_ != nullptr, "Failed to start Logger thread.");
                }

                
                ~Logger(){
                    std::cerr << "Flushing  and closing logger for "<< file_name_ << '\n';
                    while (queue.size()) {
                        using namespace std::literals::chrono_literals;
                        std::this_thread::sleep_for(1s);
                    }

                    running_ = false;
                    logger_thread_ -> join();
                    file_.close();
                }

                Logger() = delete;
                Logger(const Logger&) = delete;
                Logger(Logger&&) = delete;
                Logger& operator=(const Logger&)=delete;
                Logger& operator=(Logger&&)=delete;
                
                auto pushValue(const LogElement& log_element)noexcept {
                    *(queue.getNextToWrite()) = log_element;
                    queue.updateWriteIndex();
                }
                
                auto pushValue(const char value) noexcept {
                    pushValue(LogElement{.type_=LogType::CHAR,.u_={.c = value}});
                }
                auto pushValue(const char* value )noexcept {
                    while (*value) {
                        pushValue(*value);
                        ++value;
                    
                    }
                }

                auto pushValue(const std::string& value)noexcept{
                    pushValue(value.c_str());
                }

                auto pushValue(const int value) noexcept{
                    pushValue(LogElement{
                          .type_=LogType::INTEGER,.u_={.i = value}
                    });
                }
                auto pushValue(const long value) noexcept {
                     pushValue(LogElement{
                         .type_=LogType::LONG_INTEGER,
                         .u_={
                              .l = value
                         }
                     });
                }

                auto pushValue(const long long value) noexcept {
                    pushValue(LogElement{.type_=LogType::LONG_LONG_INTEGER,.u_={
                         .ll = value
                    }});
                }


                auto pushValue(const unsigned value)noexcept{
                    pushValue(LogElement{
                         .type_=LogType::UNSIGNED_INTEGER,
                         .u_={.u = value}
                    });
                }

               auto pushValue(const unsigned long value) noexcept {
                pushValue(LogElement{
                    .type_=LogType::UNSIGNED_LONG_INTEGER,
                              .u_={.ul = value}});
               }
             auto pushValue(const unsigned long long value) noexcept {
                pushValue(LogElement{ .type_=LogType::UNSIGNED_LONG_LONG_INTEGER,
                                      .u_={.ull = value}});
             }
            auto pushValue(const float value) noexcept {
               pushValue(LogElement{.type_=LogType::FLOAT, .u_={.f = value}});
             }
            auto pushValue(const double value) noexcept {
               pushValue(LogElement{.type_=LogType::DOUBLE, .u_={.d = value}});
             }

             template<typename T,typename ... A>
             auto log (const char* s, const T &value, A...args) noexcept{
                  while (*s) {
                    if (*s == '%')
                    {
                         if(*(s + 1) == '%') [[unlikely]] {
                               ++s;

                         }else
                         {
                              pushValue(value);
                              log(s+1,args...);
                              return;
                         }
                         
                    }
                    pushValue(*s++);
                  
                  }
                  hft::assertions::FATAL("extra arguments provided to log()");
             }

             auto log(const char* s)noexcept{
               while (*s) {
                    if (*s == '%')
                    {
                         if(*(s+1) == '%') [[unlikely]]{
                               ++s;
                         }else{
                          hft::assertions::FATAL("missing arguments to log()");
                         }

                         
                    }
                    pushValue(*s++);
               }
             }



                
          
      };
      
}