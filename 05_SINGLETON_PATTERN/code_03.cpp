// Meyer's Singleton pattern (safest) 

#include <iostream>
#include <string>

using namespace std;

class Logger{
    private:
        // private constructor
        Logger(){
            cout<<"[Meyer's singleton] : logger initialized\n";
        }

        // option destructor (private): so no once can delete the object form outside
        ~Logger(){
            cout<<"[Meyer's singleton] : logger destroyed cleanly\n";
        }
    
    public:
        // delete copy and move constructors and assignments
        Logger(const Logger&) = delete;
        Logger& operator=(Logger&) = delete;

        Logger(Logger&&) = delete;
        Logger& operator=(Logger&&) = delete;

        // c++ 11 -: Global access point (thread safe & lazy)
        static Logger& getInstance(){
            static Logger instance; // magical line (handles everything internally)
            return instance;
        } 

        void log(const string& message){
            cout<<"[Log] : "<<message<<"\n";
        }
};


int main(){
    // reference & mein recieve karna zaroori hai
    Logger& log1 = Logger::getInstance();
    log1.log("User logged in");

    Logger& log2 = Logger::getInstance();
    log2.log("order placed");

    if(&log1 == &log2){
        cout<<"Confirm : both objects are  same object";
    }

    return 0;
}