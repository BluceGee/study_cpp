#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <queue>
#include <chrono>
#include <string>
#include <functional>

// 1. 基本的std::scoped_lock使用示例
void basic_scoped_lock_example() {
    std::cout << "\n1. 基本的std::scoped_lock使用示例\n";
    std::cout << "--------------------------------\n";
    
    std::mutex mtx;
    int shared_data = 0;
    
    // 创建一个线程，使用std::scoped_lock保护共享数据
    std::thread t([&]() {
        // 使用std::scoped_lock锁定互斥量
        std::scoped_lock lock(mtx);
        
        // 临界区：访问共享数据
        shared_data = 42;
        std::cout << "线程1: 设置shared_data = " << shared_data << std::endl;
        
        // 离开作用域时，锁自动释放
    });
    
    // 主线程等待线程1完成
    t.join();
    
    std::cout << "主线程: shared_data = " << shared_data << std::endl;
}

// 2. 锁定多个互斥量
void multiple_mutexes_example() {
    std::cout << "\n2. 锁定多个互斥量\n";
    std::cout << "-------------------\n";
    
    std::mutex mtx1, mtx2;
    int data1 = 0, data2 = 0;
    
    // 线程1
    std::thread t1([&]() {
        for (int i = 0; i < 3; ++i) {
            // 同时锁定两个互斥量
            std::scoped_lock lock(mtx1, mtx2);
            
            // 访问两个受保护的共享变量
            data1++;
            data2++;
            std::cout << "线程1: data1 = " << data1 << ", data2 = " << data2 << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    // 线程2
    std::thread t2([&]() {
        for (int i = 0; i < 3; ++i) {
            // 以相同的顺序锁定互斥量
            std::scoped_lock lock(mtx1, mtx2);
            
            // 访问两个受保护的共享变量
            data1 += 2;
            data2 += 2;
            std::cout << "线程2: data1 = " << data1 << ", data2 = " << data2 << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    t1.join();
    t2.join();
    
    std::cout << "最终结果: data1 = " << data1 << ", data2 = " << data2 << std::endl;
}

// 3. 避免死锁的实际应用
void deadlock_prevention_example() {
    std::cout << "\n3. 避免死锁的实际应用\n";
    std::cout << "------------------------\n";
    
    std::mutex mtx_a, mtx_b;
    int resource_a = 100, resource_b = 200;
    
    // 线程1
    std::thread t1([&]() {
        for (int i = 0; i < 2; ++i) {
            // 使用std::scoped_lock同时锁定两个互斥量，自动避免死锁
            std::scoped_lock lock(mtx_a, mtx_b);
            
            // 交换资源
            std::swap(resource_a, resource_b);
            std::cout << "线程1: 交换资源 - resource_a = " << resource_a 
                      << ", resource_b = " << resource_b << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
    });
    
    // 线程2 - 注意这里我们使用不同的锁定顺序
    std::thread t2([&]() {
        for (int i = 0; i < 2; ++i) {
            // std::scoped_lock会自动以相同的顺序锁定互斥量，避免死锁
            std::scoped_lock lock(mtx_b, mtx_a);  // 顺序不同，但scoped_lock会处理
            
            // 交换资源
            std::swap(resource_a, resource_b);
            std::cout << "线程2: 交换资源 - resource_a = " << resource_a 
                      << ", resource_b = " << resource_b << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
    });
    
    t1.join();
    t2.join();
    
    std::cout << "最终资源值: resource_a = " << resource_a 
              << ", resource_b = " << resource_b << std::endl;
}

// 4. 与其他互斥量类型一起使用
class ThreadSafeData {
private:
    int data;
    mutable std::timed_mutex mtx;  // 使用timed_mutex而不是普通mutex
    
public:
    ThreadSafeData(int value) : data(value) {}
    
    // 使用std::scoped_lock保护getter方法
    int get_data() const {
        std::scoped_lock lock(mtx);  // 可以和timed_mutex一起使用
        return data;
    }
    
    // 使用std::scoped_lock保护setter方法
    void set_data(int value) {
        std::scoped_lock lock(mtx);
        data = value;
    }
};

void use_with_other_mutex_types() {
    std::cout << "\n4. 与其他互斥量类型一起使用\n";
    std::cout << "----------------------------\n";
    
    ThreadSafeData ts_data(100);
    
    std::thread t([&]() {
        ts_data.set_data(200);
        std::cout << "线程: 设置数据为200\n";
    });
    
    t.join();
    
    std::cout << "主线程: 获取数据 = " << ts_data.get_data() << std::endl;
}

// 5. 与std::unique_lock的比较
void compare_with_unique_lock() {
    std::cout << "\n5. 与std::unique_lock的比较\n";
    std::cout << "---------------------------\n";
    
    std::mutex mtx;
    int data = 0;
    
    // 使用std::scoped_lock
    auto use_scoped_lock = [&]() {
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < 1000; ++i) {
            std::scoped_lock lock(mtx);
            data++;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "使用std::scoped_lock: 1000次操作耗时 " << duration.count() << " 微秒\n";
    };
    
    // 使用std::unique_lock
    auto use_unique_lock = [&]() {
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < 1000; ++i) {
            std::unique_lock<std::mutex> lock(mtx);
            data++;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "使用std::unique_lock: 1000次操作耗时 " << duration.count() << " 微秒\n";
    };
    
    use_scoped_lock();
    use_unique_lock();
    
    std::cout << "注意：std::scoped_lock通常比std::unique_lock更高效，" 
              << "因为它不需要管理锁的状态。\n";
}

// 6. 实际应用示例：线程安全队列
class ThreadSafeQueue {
private:
    std::queue<int> queue;
    mutable std::mutex mtx;  // 用于保护队列操作
    
public:
    // 添加元素到队列
    void push(int value) {
        std::scoped_lock lock(mtx);
        queue.push(value);
    }
    
    // 从队列中获取元素（如果队列为空则返回false）
    bool pop(int& value) {
        std::scoped_lock lock(mtx);
        
        if (queue.empty()) {
            return false;
        }
        
        value = queue.front();
        queue.pop();
        return true;
    }
    
    // 检查队列是否为空
    bool empty() const {
        std::scoped_lock lock(mtx);
        return queue.empty();
    }
    
    // 获取队列大小
    size_t size() const {
        std::scoped_lock lock(mtx);
        return queue.size();
    }
};

void thread_safe_queue_example() {
    std::cout << "\n6. 实际应用示例：线程安全队列\n";
    std::cout << "----------------------------\n";
    
    ThreadSafeQueue queue;
    
    // 生产者线程：向队列添加元素
    std::thread producer([&]() {
        for (int i = 1; i <= 10; ++i) {
            queue.push(i);
            std::cout << "生产者: 添加元素 " << i << " 到队列\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    // 消费者线程：从队列获取元素
    std::thread consumer([&]() {
        int value;
        for (int i = 0; i < 10; ++i) {
            while (!queue.pop(value)) {
                // 队列为空，等待
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            std::cout << "消费者: 从队列获取元素 " << value << "\n";
        }
    });
    
    producer.join();
    consumer.join();
    
    std::cout << "生产者-消费者示例完成\n";
}

// 7. 多线程数据处理示例
class DataProcessor {
private:
    std::vector<int> data;
    mutable std::mutex data_mutex;
    mutable std::mutex result_mutex;
    int processed_count = 0;
    
public:
    DataProcessor(size_t size) {
        // 初始化数据
        data.reserve(size);
        for (size_t i = 0; i < size; ++i) {
            data.push_back(i + 1);
        }
    }
    
    // 处理数据的一部分
    void process_chunk(int start, int end) {
        for (int i = start; i < end; ++i) {
            // 使用std::scoped_lock锁定数据互斥量
            std::scoped_lock lock(data_mutex);
            
            // 处理数据（这里简单地平方）
            data[i] *= data[i];
            
            // 更新处理计数，使用不同的互斥量
            {
                std::scoped_lock lock(result_mutex);
                processed_count++;
            }
            
            // 模拟处理时间
            std::this_thread::sleep_for(std::chrono::microseconds(10));
        }
    }
    
    // 获取处理结果
    void print_results() const {
        std::scoped_lock lock(data_mutex);
        
        std::cout << "处理后的前10个数据: ";
        for (size_t i = 0; i < std::min(data.size(), static_cast<size_t>(10)); ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << "..." << std::endl;
    }
    
    int get_processed_count() const {
        std::scoped_lock lock(result_mutex);
        return processed_count;
    }
};

void multi_threaded_data_processing() {
    std::cout << "\n7. 多线程数据处理示例\n";
    std::cout << "------------------------\n";
    
    const size_t data_size = 1000;
    DataProcessor processor(data_size);
    
    // 拆分为4个线程处理
    const int num_threads = 4;
    const int chunk_size = data_size / num_threads;
    std::vector<std::thread> threads;
    
    // 创建线程
    for (int i = 0; i < num_threads; ++i) {
        int start = i * chunk_size;
        int end = (i == num_threads - 1) ? data_size : start + chunk_size;
        threads.emplace_back(&DataProcessor::process_chunk, &processor, start, end);
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        t.join();
    }
    
    processor.print_results();
    std::cout << "总共处理了 " << processor.get_processed_count() << " 个数据项\n";
}

int main() {
    std::cout << "C++17 std::scoped_lock 示例\n";
    std::cout << "=========================\n";
    
    // 调用所有示例函数
    basic_scoped_lock_example();
    multiple_mutexes_example();
    deadlock_prevention_example();
    use_with_other_mutex_types();
    compare_with_unique_lock();
    thread_safe_queue_example();
    multi_threaded_data_processing();
    
    std::cout << "\n=========================\n";
    std::cout << "所有示例演示完成！\n";
    
    return 0;
}