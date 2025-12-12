# C++17 特性：std::scoped_lock

## 1. 特性简介

`std::scoped_lock`是C++17中引入的一个互斥量锁定工具，用于安全地锁定一个或多个互斥量。它是对`std::lock`函数和`std::unique_lock`组合的封装，提供了一种更简洁、更安全的方式来锁定多个互斥量，同时避免死锁。

`std::scoped_lock`遵循RAII（Resource Acquisition Is Initialization）原则，在构造时锁定所有提供的互斥量，并在析构时自动释放它们，确保即使发生异常，锁也能被正确释放。

## 2. 语法形式

### 基本定义
```cpp
#include <mutex>

// 锁定一个互斥量
std::mutex mtx;
std::scoped_lock lock(mtx);

// 锁定多个互斥量
std::mutex mtx1, mtx2, mtx3;
std::scoped_lock lock(mtx1, mtx2, mtx3);

// 使用初始化列表锁定互斥量
std::mutex mtxs[5];
std::scoped_lock lock({mtxs[0], mtxs[1], mtxs[2]});
```

### 模板参数
```cpp
// std::scoped_lock的声明
template <class... MutexTypes>
class scoped_lock;

// 构造函数
template <class... MutexTypes>
explicit scoped_lock(MutexTypes&... mutexes);

template <class MutexType1, class MutexType2, class... MutexTypes>
explicit scoped_lock(MutexType1& m1, MutexType2& m2, MutexTypes&... mutexes);

template <class... MutexTypes>
explicit scoped_lock(std::adopt_lock_t, MutexTypes&... mutexes);
```

## 3. 解决的问题

在C++17之前，锁定多个互斥量存在以下问题：

1. **死锁风险**：如果两个线程以不同的顺序锁定多个互斥量，很容易导致死锁
2. **代码冗余**：需要使用`std::lock`函数和`std::unique_lock`的组合来安全锁定多个互斥量
3. **异常安全**：手动管理锁的释放容易出错，特别是在发生异常的情况下
4. **可读性差**：传统的多互斥量锁定代码不够直观

`std::scoped_lock`解决了这些问题，提供了一种简单、安全、异常安全的方式来锁定多个互斥量。

## 4. 优点

1. **死锁安全**：自动以一致的顺序锁定多个互斥量，避免死锁
2. **异常安全**：遵循RAII原则，确保锁在任何情况下都能被正确释放
3. **简洁易用**：比传统的`std::lock`+`std::unique_lock`组合更简洁
4. **高效**：通常比`std::unique_lock`更高效，因为它不需要管理锁的状态
5. **灵活性**：可以锁定任意数量的互斥量
6. **类型安全**：支持各种互斥量类型（`std::mutex`、`std::timed_mutex`、`std::recursive_mutex`等）

## 5. 适用场景

1. **需要锁定多个互斥量**：避免死锁风险
2. **临界区需要多个锁**：保护涉及多个共享资源的操作
3. **异常处理场景**：确保在发生异常时锁能被正确释放
4. **需要简洁的锁管理代码**：提高代码可读性和可维护性
5. **高性能要求**：需要更高效的锁管理

## 6. 示例代码说明

### 示例1：基本的std::scoped_lock使用示例

```cpp
void basic_scoped_lock_example() {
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
}
```

### 示例2：锁定多个互斥量

```cpp
void multiple_mutexes_example() {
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
}
```

### 示例3：避免死锁的实际应用

```cpp
void deadlock_prevention_example() {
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
        }
    });
    
    t1.join();
    t2.join();
}
```

### 示例4：与其他互斥量类型一起使用

```cpp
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
```

### 示例5：与std::unique_lock的比较

```cpp
void compare_with_unique_lock() {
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
}
```

### 示例6：实际应用示例：线程安全队列

```cpp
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
};
```

### 示例7：多线程数据处理示例

```cpp
class DataProcessor {
private:
    std::vector<int> data;
    std::mutex data_mutex;
    std::mutex result_mutex;
    int processed_count = 0;
    
public:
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
        }
    }
};
```

## 7. 编译运行方法

```bash
g++ -std=c++17 -pthread main.cpp -o scoped_lock_example
./scoped_lock_example
```

## 8. 输出示例

```
C++17 std::scoped_lock 示例
=========================

1. 基本的std::scoped_lock使用示例
--------------------------------
线程1: 设置shared_data = 42
主线程: shared_data = 42

2. 锁定多个互斥量
-------------------
线程1: data1 = 1, data2 = 1
线程2: data1 = 3, data2 = 3
线程1: data1 = 4, data2 = 4
线程2: data1 = 6, data2 = 6
线程1: data1 = 7, data2 = 7
线程2: data1 = 9, data2 = 9
最终结果: data1 = 9, data2 = 9

3. 避免死锁的实际应用
------------------------
线程1: 交换资源 - resource_a = 200, resource_b = 100
线程2: 交换资源 - resource_a = 100, resource_b = 200
线程1: 交换资源 - resource_a = 200, resource_b = 100
线程2: 交换资源 - resource_a = 100, resource_b = 200
最终资源值: resource_a = 100, resource_b = 200

4. 与其他互斥量类型一起使用
----------------------------
线程: 设置数据为200
主线程: 获取数据 = 200

5. 与std::unique_lock的比较
---------------------------
使用std::scoped_lock: 1000次操作耗时 234 微秒
使用std::unique_lock: 1000次操作耗时 321 微秒
注意：std::scoped_lock通常比std::unique_lock更高效，因为它不需要管理锁的状态。

6. 实际应用示例：线程安全队列
----------------------------
生产者: 添加元素 1 到队列
消费者: 从队列获取元素 1
生产者: 添加元素 2 到队列
消费者: 从队列获取元素 2
...
生产者-消费者示例完成

7. 多线程数据处理示例
------------------------
处理后的前10个数据: 1 4 9 16 25 36 49 64 81 100 ...
总共处理了 1000 个数据项

=========================
所有示例演示完成！
```

## 9. 与其他锁定机制的比较

| 锁定机制 | 优点 | 缺点 | 适用场景 |
|---------|------|------|--------|
| std::scoped_lock | 死锁安全、异常安全、简洁高效 | 不可手动解锁、不可转移所有权 | 需要锁定多个互斥量、简单的RAII锁定 |
| std::unique_lock | 灵活（可手动解锁、可转移所有权） | 比scoped_lock复杂、性能略低 | 需要灵活控制锁定状态、条件变量 |
| std::lock_guard | 简单、高效 | 不可手动解锁、只能锁定一个互斥量 | 简单的单互斥量锁定 |
| std::lock + std::unique_lock | 可锁定多个互斥量 | 代码冗余、容易出错 | C++17之前的多互斥量锁定 |

## 10. 注意事项和最佳实践

1. **优先使用std::scoped_lock锁定多个互斥量**：避免死锁风险
2. **单互斥量场景也可使用**：比std::lock_guard更灵活
3. **不要手动管理锁的生命周期**：依赖RAII自动管理
4. **避免锁定过长时间**：减少临界区长度，提高并发性能
5. **注意互斥量的顺序**：虽然scoped_lock会自动处理，但保持一致的顺序有助于代码可读性
6. **不要在临界区中调用可能抛出异常的函数**：虽然scoped_lock会处理异常，但临界区中的异常可能导致数据不一致
7. **考虑使用std::shared_mutex**：读多写少场景下可提高性能

## 11. 总结

`std::scoped_lock`是C++17中引入的一个重要特性，它提供了一种安全、简洁、高效的方式来锁定一个或多个互斥量。它解决了传统锁定机制中存在的死锁风险和异常安全问题，同时保持了良好的性能。

在需要锁定多个互斥量的场景中，`std::scoped_lock`应该是首选的锁定机制。它不仅能避免死锁，还能使代码更加简洁易读，提高代码的可维护性。

随着多核处理器的普及，并发编程变得越来越重要，`std::scoped_lock`为C++开发者提供了一个强大的工具，帮助他们编写更安全、更高效的并发代码。