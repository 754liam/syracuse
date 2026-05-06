#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <queue>


using namespace std;

class ThreadPool{
    public:
        ThreadPool(int thread_count){
            this->thread_count = thread_count;
            this->stop = false;
            for (int i = 0; i < thread_count; i++){
                (this->threads).push_back(thread(&ThreadPool::run_threads, this));
            }
        }
        ~ThreadPool(){
            this->stop = true;
            for (auto &t : threads){
                cout << "hi" << endl;
                condition.notify_one();
                t.join();
            }
            
        }
        void enqueue(function<void()> task){
            unique_lock<mutex> lock(this->mtx);
            q.push(task);
            condition.notify_one();
        }
        void run_threads(void){
            while(1){
                unique_lock<mutex> lock(this->mtx);
                if (stop && q.size() == 0){
                    break;
                }
                do{
                    condition.wait(lock);
                }
                while (q.size() == 0 && !stop);
                if (stop && q.size() == 0){
                    break;
                }
                function<void()> my_function = q.front();
                q.pop();
                lock.unlock();
                my_function();
                if (stop && q.size() == 0){
                    break;
                }
                
            }
        }


    private:
        int thread_count;
        vector<thread> threads;
        mutex mtx;
        condition_variable condition;
        queue<function<void()>> q;
        bool stop;


};

void runnable(){
    cout << "Example instance." << endl;
}

int main(){
    ThreadPool my_pool = ThreadPool(3);
    my_pool.enqueue(runnable);
    return EXIT_SUCCESS;
}
