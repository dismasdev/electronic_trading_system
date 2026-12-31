#include "hft/logging/logging.hpp"
int main(int,char**){
    char c = 'd';
    int i = 3;
    unsigned long ul = 65;
    float f = 3.4;
    double d = 34.56;
    const char* s = "test C-str";
    std::string s1 = "test text";
    hft::logging::Logger logger("example.log");
    logger.log("logging a char:% an int: % and an unsigned: % \n",c,i,ul);
    logger.log("Logging a float:% and a double:%\n", f, d);
    logger.log("Logging a C-string:'%'\n", s);
    logger.log("Logging a string:'%'\n", s1);



}