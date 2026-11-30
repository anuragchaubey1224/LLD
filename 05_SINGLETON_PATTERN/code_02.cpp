// double checked locking (DCL)
// thread safe singleton (with mutex)

#include <iostream>
#include <mutex>

using namespace std;


class Logger{
    private:
        static atomic<Logger*> instance; // atomic prevents the memory reordering
        static mutex mtx;

        // private constructor
        Logger(){
            cout<<"[DCL Thread Safe] : logger initialized\n";
        }
    
    public:
        // delete the copy and move constructors and assignments
        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;
        Logger(Logger&&) = delete;
        Logger& operator=(Logger&&) = delete;

        // Double checked locking (dcl)
        static Logger* getInstance(){
            Logger* temp = instance.load(memory_order_acquire);

            if(temp == nullptr){        // first check : without lock (fast)
                lock_guard<mutex> lock(mtx); // apply lock
                temp = instance.load(memory_order_relaxed);

                if(temp == nullptr){        // second check : (safe inside lock)
                    temp = new Logger();
                    instance.store(temp,memory_order_release);
                }
            }

            return temp;
        }

        void log(const string& message){
            cout<<"[LOG] : "<<message<<"\n";
        }
};


atomic<Logger*> Logger::instance{nullptr};
mutex Logger::mtx;

int main(){
    Logger* log1 = Logger::getInstance();
    log1->log("thread safe log 1");
    
    Logger* log2 = Logger::getInstance();
    log2->log("thread safe log 2");

    if(log1 == log2){
        cout<<"confirm : both pointers point to same object!\n";
    }

    return 0;
}
