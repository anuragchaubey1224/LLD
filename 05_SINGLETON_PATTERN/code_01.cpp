// simple singleton pattern (single threaded)
// not thread safe
// 2 threads can enter the critical section (means 2 instances can get created if thread 1 prempts before actual thread creation)

#include <iostream>
#include <string>

using namespace std;

class Logger{
    private:
        static Logger* instance;

        // private constructor
        Logger(){
            cout<<"[Classic] logger initialized\n";
        }
    
    public:
        // delete the copy & move operations [constructor, assignment] (so that no object can be created form outside)
        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;
        // move 
        Logger(Logger&&) = delete;
        Logger& operator=(Logger&&) = delete;

        // global access point (not thread safe)
        static Logger* getInstance(){
            if(instance == nullptr){
                instance = new Logger();
            }

            return instance;
        }

        void log(const string& message){
            cout<<"[LOG] : "<<message<<"\n";
        }
};


// static member definition (outside the class)
Logger* Logger::instance = nullptr;

int main(){
    Logger* log1 = Logger::getInstance();
    log1->log("first message");

    Logger* log2 = Logger::getInstance();
    log2->log("second message");

    if(&log1 == &log2){
        cout<<"both log1 ad log2 are pointing towards the same object\n";
    }

    return 0;
}
