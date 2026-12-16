# muduo 类设计说明（按功能分类）

> 本文档覆盖 `muduo/base`、`muduo/net`（含 `http`、`inspect`、[`poller`](file:///c:/study/muduo/muduo/net/Poller.h)、`protobuf`、`protorpc`）、`examples`、`contrib` 中的主要类。
> 每个类给出两点：**作用**（它解决什么问题）与**设计思路**（为什么这样设计、关键实现手法）。
> 阅读顺序建议：先看第十五节的整体设计思想，再按需查阅各分类。

## 目录

1. [基础工具与类型](#一基础工具与类型)
2. [时间与日期](#二时间与日期)
3. [并发与同步](#三并发与同步)
4. [日志与文件](#四日志与文件)
5. [进程与线程信息、异常](#五进程与线程信息异常)
6. [Reactor 与事件循环](#六reactor-与事件循环)
7. [地址与套接字](#七地址与套接字)
8. [缓冲区与压缩](#八缓冲区与压缩)
9. [TCP 连接管理](#九tcp-连接管理)
10. [HTTP 服务](#十http-服务)
11. [内省与监控](#十一内省与监控)
12. [Protobuf 编解码与 RPC](#十二protobuf-编解码与-rpc)
13. [示例程序中的类](#十三示例程序中的类)
14. [contrib 扩展](#十四contrib-扩展)
15. [整体设计思想](#十五整体设计思想)

---

## 一、基础工具与类型

### noncopyable — [muduo/base/noncopyable.h:7](file:///c:/study/muduo/muduo/base/noncopyable.h)
- **作用**：所有"资源独占"对象（锁、线程、socket、日志文件等）的基类，禁止拷贝与赋值。
- **设计思路**：拷贝构造与拷贝赋值声明为 `private`（C++11 用 `= delete`），构造/析构为 `protected`，只能被派生类使用。空基类不占空间（EBO），零成本。

### copyable — [muduo/base/copyable.h:10](file:///c:/study/muduo/muduo/base/copyable.h)
- **作用**：与 [`noncopyable`](file:///c:/study/muduo/muduo/base/noncopyable.h) 相反的空标记基类，用于强调"该类型是值语义、可随意拷贝"。
- **设计思路**：仅作为可读性标签（如 [`Timestamp`](file:///c:/study/muduo/muduo/base/Timestamp.h)、[`Buffer`](file:///c:/study/muduo/muduo/net/Buffer.h) 继承它），没有运行时开销，也便于后续统一加接口。

### 类型别名与转换工具 — [muduo/base/Types.h](file:///c:/study/muduo/muduo/base/Types.h)
- **作用**：定义 `muduo::string`、`memZero()`、`implicit_cast<To>()`、`down_cast<To>()`。
- **设计思路**：
  - `memZero` 防止 `memset` 被编译器优化删除（安全擦除）。
  - `implicit_cast` 只允许"隐式转换合法"的方向，避免 `static_cast` 误用（例如把 `int` 强转成 `enum`）。
  - `down_cast` 向下转型，debug 下用 `dynamic_cast` 校验，release 下退化为 `static_cast`，兼顾安全与性能。

### StringPiece / StringArg — [muduo/base/StringPiece.h:69](file:///c:/study/muduo/muduo/base/StringPiece.h)
- **作用**：字符串"视图"类型，函数参数传递字符串时避免构造 `std::string` 的堆分配与拷贝。
- **设计思路**：
  - [`StringPiece`](file:///c:/study/muduo/muduo/base/StringPiece.h) 只持 `const char* ptr_ + size_t length_`，不拥有内存，可由 `const char*`、`std::string`、`StringPiece` 隐式构造。
  - [`StringArg`](file:///c:/study/muduo/muduo/base/StringPiece.h) 专门承接临时 `const char*`（含 `std::string::c_str()` 产生的临时对象），用 `std::string` 成员"续命"，解决"视图指向已销毁临时对象"的悬垂问题。

---

## 二、时间与日期

### Timestamp — [muduo/base/Timestamp.h:23](file:///c:/study/muduo/muduo/base/Timestamp.h)
- **作用**：微秒精度的 UTC 时间戳值类型，全库统一的时间表示（事件回调、定时器、日志都用它）。
- **设计思路**：
  - 内部只存 `int64_t microSecondsSinceEpoch_`，是纯值类型（继承 [`copyable`](file:///c:/study/muduo/muduo/base/copyable.h)），可自由拷贝、比较、作为 map key。
  - 通过 `boost::equality_comparable / less_than_comparable` 自动生成 `!=`、`>`、`<=` 等运算符。
  - 提供 `now()`（`gettimeofday`）、`invalid()`（0 表示无效）、`fromUnixTime`、`timeDifference`、`addTime` 等自由函数。

### Date — [muduo/base/Date.h:23](file:///c:/study/muduo/muduo/base/Date.h)
- **作用**：日历日期（年月日）的不可变值类型。
- **设计思路**：内部存**儒略日数**（`julianDayNumber_`）而非年月日，这样日期加减、比较、跨月跨年计算都变成整数运算；[`YearMonthDay`](file:///c:/study/muduo/muduo/base/Date.h) 结构体只在需要展示时转换。避免了对 `mktime/localtime` 的依赖与时区干扰。

### TimeZone / DateTime — [muduo/base/TimeZone.h:40](file:///c:/study/muduo/muduo/base/TimeZone.h)
- **作用**：时区转换（UTC ↔ 本地时间），支持夏令时。
- **设计思路**：
  - [`DateTime`](file:///c:/study/muduo/muduo/base/TimeZone.h) 是 `struct tm` 的轻量替代，字段固定、可 memcpy 比较。
  - [`TimeZone`](file:///c:/study/muduo/muduo/base/TimeZone.h) 用 pimpl（`shared_ptr<Data>`）持有解析后的 `/usr/share/zoneinfo` 时区数据，拷贝只是引用计数加一，转换时按过渡点表二分查找。提供 `UTC()`、`China()` 等单例。

---

## 三、并发与同步

### AtomicIntegerT / AtomicInt32 / AtomicInt64 — [muduo/base/Atomic.h:19](file:///c:/study/muduo/muduo/base/Atomic.h)
- **作用**：无锁原子整数，用于统计计数、连接数、线程编号等。
- **设计思路**：用 GCC 内建函数 `__sync_val_compare_and_swap`、`__sync_fetch_and_add`、`__sync_lock_test_and_set` 实现，`volatile` 修饰成员防止寄存器缓存。非拷贝（`noncopyable`），保证同一原子量只有一个所有者。

### MutexLock / MutexLockGuard — [muduo/base/Mutex.h:124](file:///c:/study/muduo/muduo/base/Mutex.h)
- **作用**：互斥锁封装及 RAII 加锁守卫。
- **设计思路**：
  - `MutexLock` 内部 `pthread_mutex_t`，并额外记录持有者 `holder_`（线程号），提供 `isLockedByThisThread()`、`assertLocked()` 便于断言与调试。
  - 文件开头定义了一套**线程安全注解宏**（[`CAPABILITY`](file:///c:/study/muduo/muduo/base/Mutex.h)、`GUARDED_BY`、`REQUIRES`、`NO_THREAD_SAFETY_ANALYSIS` 等），配合 clang 静态检查成员是否在锁保护下访问。
  - `MutexLockGuard` 构造加锁、析构解锁；宏 `#define MutexLockGuard(x) error "Missing guard object name"` 防止写出临时对象 `MutexLockGuard(mutex)` 导致立即解锁。
  - [`UnassignGuard`](file:///c:/study/muduo/muduo/base/Mutex.h) 用于条件变量等待期间临时清除 holder。

### Condition — [muduo/base/Condition.h:16](file:///c:/study/muduo/muduo/base/Condition.h)
- **作用**：条件变量，必须与 `MutexLock` 配对使用。
- **设计思路**：构造时绑定 `MutexLock&`；`wait()` 内部先 `UnassignGuard` 清除锁持有者标记，`pthread_cond_wait` 返回后再恢复，保证 holder 记录与真实加锁状态一致。另提供 `waitForSeconds` 超时版本。

### CountDownLatch — [muduo/base/CountDownLatch.h:15](file:///c:/study/muduo/muduo/base/CountDownLatch.h)
- **作用**：倒计时门闩，用于"等待 N 个事件就绪"（典型：等待线程启动、等待所有连接建立/断开）。
- **设计思路**：`mutex + condition + count`，`countDown()` 减到 0 时广播；`wait()` 在 count 非 0 时循环等待。一次性使用（不可重置），语义简单无歧义。

### Thread — [muduo/base/Thread.h:20](file:///c:/study/muduo/muduo/base/Thread.h)
- **作用**：`pthread_create` 的面向对象封装，支持 `start()`、`join()`、取 `tid()`、设置名字。
- **设计思路**：
  - 内部 `CountDownLatch latch_`：`start()` 后等新线程真正运行到函数体才返回，避免"线程还没起来就访问其 tid/状态"的竞态。
  - `static AtomicInt32 numCreated_` 生成默认线程名（`Thread1`、`Thread2`…）。
  - `CurrentThread::tid()` 缓存线程号到 `__thread` 变量，日志与断言都靠它标识线程。

### ThreadPool — [muduo/base/ThreadPool.h:20](file:///c:/study/muduo/muduo/base/ThreadPool.h)
- **作用**：固定大小的工作线程池，供"业务线程"模型使用。
- **设计思路**：`std::deque<Task>` + `notEmpty`/`notFull` 两个条件变量；`setMaxQueueSize` 为 0 表示无界；`threadInitCallback_` 允许每个线程启动时做初始化（如设置日志、绑定 CPU）。任务为 `std::function<void()>`，与具体业务解耦。

### BlockingQueue\<T\> — [muduo/base/BlockingQueue.h:19](file:///c:/study/muduo/muduo/base/BlockingQueue.h)
- **作用**：无界阻塞队列，生产者-消费者模型的基础组件。
- **设计思路**：`std::deque` + `notEmpty` 条件变量；`take()` 用 `while` 循环等待，防御虚假唤醒；`drain()` 一次性取空，便于批量处理。

### BoundedBlockingQueue\<T\> — [muduo/base/BoundedBlockingQueue.h:19](file:///c:/study/muduo/muduo/base/BoundedBlockingQueue.h)
- **作用**：有界阻塞队列，自带背压（队列满时生产者阻塞）。
- **设计思路**：用 `boost::circular_buffer<T>` 作为环形缓冲，避免 `deque` 的节点分配；同时维护 `notEmpty` 与 `notFull`，容量上限由模板参数给定。

### ThreadLocal\<T\> — [muduo/base/ThreadLocal.h:18](file:///c:/study/muduo/muduo/base/ThreadLocal.h)
- **作用**：线程局部存储（TLS）的包装，每个线程一份独立 [`T`](file:///c:/study/muduo/muduo/base/Logging.cc)。
- **设计思路**：**每个 [`ThreadLocal`](file:///c:/study/muduo/muduo/base/ThreadLocal.h) 对象**创建一个 `pthread_key_t`，并注册析构函数 `delete` 堆上的 `T`；`value()` 首次访问时懒创建。相比 `__thread`，它支持非 POD 类型且能自动析构。

### ThreadLocalSingleton\<T\> — [muduo/base/ThreadLocalSingleton.h:18](file:///c:/study/muduo/muduo/base/ThreadLocalSingleton.h)
- **作用**：每线程单例，常用于"每线程一个内存池 / 一个日志缓冲"。
- **设计思路**：用 `__thread T* t_value_` 做快速路径（无锁、无函数调用开销），再用 `pthread_key` 注册 [`Deleter`](file:///c:/study/muduo/muduo/base/ThreadLocalSingleton.h) 保证线程退出时析构，兼顾性能与正确性。

### Singleton\<T\> — [muduo/base/Singleton.h:32](file:///c:/study/muduo/muduo/base/Singleton.h)
- **作用**：进程级单例（如全局配置、全局日志）。
- **设计思路**：`pthread_once` 保证只构造一次，`atexit` 注册析构；通过 SFINAE（`detail::has_no_destroy<T>`）检测 `T` 是否定义了 `no_destroy` 标记，若有则跳过析构，规避"退出顺序不确定导致的析构悬垂"问题。

### WeakCallback / makeWeakCallback — [muduo/base/WeakCallback.h:18](file:///c:/study/muduo/muduo/base/WeakCallback.h)
- **作用**：把"成员函数 + `weak_ptr`"绑定成一个可调用对象，调用时先 `lock()`，对象已销毁就静默跳过。
- **设计思路**：解决异步回调中最常见的生命周期问题——定时器/网络回调触发时目标对象可能已析构。相比裸 `this` 捕获更安全，相比 `shared_ptr` 捕获不会延长对象寿命。

---

## 四、日志与文件

### Logger / Logger::Impl / Logger::SourceFile — [muduo/base/Logging.h:17](file:///c:/study/muduo/muduo/base/Logging.h)
- **作用**：日志前端，提供 `LOG_TRACE/DEBUG/INFO/WARN/ERROR/FATAL`、`CHECK_*` 断言宏。
- **设计思路**：
  - [`Logger`](file:///c:/study/muduo/muduo/base/Logging.h) 是临时对象，一条日志一个实例，析构时把 [`Impl`](file:///c:/study/muduo/muduo/base/Logging.h) 中缓存的格式化结果一次性输出到 stdout（或由 `OutputFunc` 转给 [`AsyncLogging`](file:///c:/study/muduo/muduo/base/AsyncLogging.h)）。
  - `Logger::SourceFile` 在**编译期**从 `__FILE__` 截出 basename，避免运行时字符串处理。
  - `Impl` 持有 `Timestamp time_`、`LogStream stream_`、`level_`、`line_`、`basename_`。
  - 提供 `setLogLevel`、`setOutput`、`setFlush`、`setTimeZone` 等全局钩子。

### LogStream / FixedBuffer / Fmt / formatSI / formatIEC — [muduo/base/LogStream.h:80](file:///c:/study/muduo/muduo/base/LogStream.h)
- **作用**：把各种类型高效格式化成文本的流式接口。
- **设计思路**：
  - `detail::FixedBuffer<SIZE>` 是栈上定长缓冲（`kSmallBuffer = 4000`、`kLargeBuffer = 4000*1000`），内置 `cookie_` 便于 GDB 观察越界。
  - 整数转换用自实现的 `convert()`（倒序写 + `memcpy` 翻转），比 `snprintf` 快；浮点走 `snprintf` 保证精度。
  - [`Fmt`](file:///c:/study/muduo/muduo/base/LogStream.h) 用于限定小数位/宽度；`formatSI`（KB/MB，1000 进制）、`formatIEC`（KiB/MiB，1024 进制）用于日志里的流量与容量展示。

### LogFile — [muduo/base/LogFile.h:22](file:///c:/study/muduo/muduo/base/LogFile.h)
- **作用**：把日志写入磁盘文件，并按大小或时间滚动。
- **设计思路**：文件名带时间戳与主机名/PID 便于定位；`kRollPerSeconds_ = 24h` 按天滚动，`rollSize_` 按大小滚动；`checkEveryN_` 次写入才检查一次文件状态，减少 `stat` 调用；`flushInterval_` 控制刷盘频率。

### AsyncLogging — [muduo/base/AsyncLogging.h:22](file:///c:/study/muduo/muduo/base/AsyncLogging.h)
- **作用**：异步日志后端，业务线程只写内存，由专用线程落盘，避免磁盘 IO 拖慢网络线程。
- **设计思路**：经典**双缓冲**：前端 `currentBuffer_` 写满后与 `nextBuffer_` 交换，已满的缓冲放入 `buffers_` 交由后端线程；后端线程用 `cond_` 唤醒，批量 `writev` 落盘。`latch_` 保证后端线程就绪后 `start()` 才返回，避免丢日志。

### ReadSmallFile / AppendFile — [muduo/base/FileUtil.h:21](file:///c:/study/muduo/muduo/base/FileUtil.h)
- **作用**：小文件读取（`/proc` 下的文件通常 < 64KB）与追加写。
- **设计思路**：[`ReadSmallFile`](file:///c:/study/muduo/muduo/base/FileUtil.h) 用 64KB 栈缓冲一次 `read` 读完，避免多次系统调用；[`AppendFile`](file:///c:/study/muduo/muduo/base/FileUtil.h) 用 `FILE*` + `setvbuf` 64KB 用户态缓冲，`append` 只做 `fwrite`，`flush` 才真正落盘。**均非线程安全**，线程安全由上层（`AsyncLogging` 单线程写、[`LogFile`](file:///c:/study/muduo/muduo/base/LogFile.h) 加锁）保证。

### GzipFile — [muduo/base/GzipFile.h:15](file:///c:/study/muduo/muduo/base/GzipFile.h)
- **作用**：zlib 流式压缩文件的 RAII 封装（日志归档、数据压缩）。
- **设计思路**：`gzFile` 句柄用 RAII 管理，实现**移动语义**（`gzFile` 不能拷贝）；提供读、追加、独占写、截断写四种打开方式，`write` 返回实际写入字节数便于上层校验。

### Exception — [muduo/base/Exception.h:15](file:///c:/study/muduo/muduo/base/Exception.h)
- **作用**：带调用栈的异常类型，`throw` 后可在 `catch` 中打印完整栈。
- **设计思路**：继承 `std::exception`，构造时用 `backtrace` 抓栈存进 `stack_`，`what()` 返回消息，`stackTrace()` 返回栈文本。把"栈信息"与"异常对象"绑定，避免抛出处信息丢失。

---

## 五、进程与线程信息、异常

### [CurrentThread](file:///c:/study/muduo/muduo/base/CurrentThread.h)（namespace）— [muduo/base/CurrentThread.h](file:///c:/study/muduo/muduo/base/CurrentThread.h)
- **作用**：当前线程信息与工具函数的命名空间集合。
- **设计思路**：`__thread t_cachedTid` 首次调用 `tid()` 时通过 `syscall(SYS_gettid)` 取真实内核线程号并缓存；`t_tidString` 预先格式化成定长串，供日志直接拼装（避免每次 `snprintf`）。另有 `sleepUsec`、`stackTrace`。

### [ProcessInfo](file:///c:/study/muduo/muduo/base/ProcessInfo.h)（namespace）— [muduo/base/ProcessInfo.h](file:///c:/study/muduo/muduo/base/ProcessInfo.h)
- **作用**：获取进程/线程的运行时信息：pid、uid、用户名、启动时间、主机名、进程名、`/proc/<pid>/stat`、打开的文件、最大 fd 数、CPU 时间、线程列表等。
- **设计思路**：以**自由函数**形式提供（无需实例），实现上直接读 `/proc` 与 `getpwuid` 等系统接口；`pid()` 用 `gettid` 缓存，`hostname`、`procname` 惰性缓存，减少重复系统调用。

---

## 六、Reactor 与事件循环

### EventLoop — [muduo/net/EventLoop.h:39](file:///c:/study/muduo/muduo/net/EventLoop.h)
- **作用**：Reactor 的核心，一个线程一个事件循环，负责驱动 [`Poller`](file:///c:/study/muduo/muduo/net/Poller.h)、分发事件、执行跨线程任务与定时器。
- **设计思路**：
  - `loop()` 循环调用 `poller_->poll()`，把就绪 [`Channel`](file:///c:/study/muduo/muduo/net/Channel.h) 交给 `Channel::handleEvent()`。
  - 用 **eventfd**（`wakeupFd_` + `wakeupChannel_`）实现唤醒：其他线程 `queueInLoop` 后写 eventfd，让阻塞在 `epoll_wait` 的 IO 线程立即返回处理任务。
  - `runInLoop` 判断当前是否 loop 线程：是则直接执行，否则入队；`queueInLoop` 无条件入队并在必要时唤醒。
  - `pendingFunctors_` 在每轮 poll 之后、`doPendingFunctors()` 中批量执行（swap 出去再执行，避免持锁回调）。
  - `threadId_` + `assertInLoopThread()` 强制"谁创建谁使用"；`boost::any context_` 支持挂载任意上下文。

### Channel — [muduo/net/Channel.h:33](file:///c:/study/muduo/muduo/net/Channel.h)
- **作用**：把一个 fd 及其关注的事件（可读/可写/错误/关闭）与回调绑定起来，是 [`EventLoop`](file:///c:/study/muduo/muduo/net/EventLoop.h) 与具体 fd 之间的桥梁。
- **设计思路**：
  - **不拥有 fd**，只记录 `fd_`、`events_`（关注）、`revents_`（本次就绪）、`index_`（在 Poller 中的状态）。
  - `tie(shared_ptr)` 保存所属对象的 `weak_ptr`，`handleEvent` 时先 `lock()` 提升为 `shared_ptr`，防止回调过程中对象被析构（解决"回调中删除自己"的经典问题）。
  - `enableReading/enableWriting/disableAll` 等只修改 `events_` 并调用 `update()` 通知 Poller。

### [Poller](file:///c:/study/muduo/muduo/net/Poller.h)（抽象基类）— [muduo/net/Poller.h](file:///c:/study/muduo/muduo/net/Poller.h)
- **作用**：IO 多路复用的抽象接口，屏蔽 epoll 与 poll 的差异。
- **设计思路**：定义 `poll(timeoutMs, activeChannels)`、`updateChannel`、`removeChannel`、`hasChannel`；内部 `ChannelMap channels_`（fd → Channel*）用于校验与查找。工厂函数 `newDefaultPoller(loop)` 在运行时选择实现（默认 epoll），做到"上层不感知底层机制"。

### EPollPoller — [muduo/net/poller/EPollPoller.h:28](file:///c:/study/muduo/muduo/net/poller/EPollPoller.h)
- **作用**：基于 `epoll` 的高性能实现（Linux 默认）。
- **设计思路**：`epollfd_` 由构造时 `epoll_create1` 创建；`EventList` 是 `std::vector<epoll_event>` 的封装，按需扩容；`Channel::index_` 标记 kNew/kAdded/kDeleted，避免重复 `EPOLL_CTL_ADD`。epoll 是**水平触发**模式，配合非阻塞 fd 使用。

### PollPoller — [muduo/net/poller/PollPoller.h:28](file:///c:/study/muduo/muduo/net/poller/PollPoller.h)
- **作用**：基于 `poll(2)` 的可移植实现（无 epoll 的平台或对照学习）。
- **设计思路**：维护 `pollfds_` 数组，`Channel::index_` 直接作为数组下标；每次 `poll` 前把 `events_` 填入 `pollfd`，返回后把 `revents` 写回对应 `Channel`。

### Timer / TimerId / TimerQueue — [muduo/net/Timer.h:26](file:///c:/study/muduo/muduo/net/Timer.h)、[muduo/net/TimerId.h:26](file:///c:/study/muduo/muduo/net/TimerId.h)、[muduo/net/TimerQueue.h:35](file:///c:/study/muduo/muduo/net/TimerQueue.h)
- **Timer 作用**：一次定时任务的数据载体（回调、到期时间、重复间隔、序号）。
- **Timer 设计思路**：纯数据类，`run()` 调用回调；`repeat_` 为真则按 `interval_` 重新入队；`sequence_` 保证同一时刻的多个定时器按创建顺序执行。
- **TimerId 作用**：不透明的定时器句柄，供 `EventLoop::cancel(TimerId)` 使用。
- **TimerId 设计思路**：`Timer*` + `sequence_` 两部分，用序号防止"指针地址被复用"导致误取消。
- **TimerQueue 作用**：管理所有定时器，并在到期时把回调投递回 loop 线程。
- **TimerQueue 设计思路**：用 **timerfd** 把"最近一个定时器的到期时间"变成可读事件，注册到 EventLoop，从而与网络事件统一处理；用 `std::set<std::pair<Timestamp, Timer*>>` 按到期时间有序存放；`activeTimers_` 与 `cancelingTimers_` 分开保存，支持"跨线程取消正在执行的重复定时器"。

### EventLoopThread — [muduo/net/EventLoopThread.h:25](file:///c:/study/muduo/muduo/net/EventLoopThread.h)
- **作用**：创建并运行一个"带 EventLoop 的线程"，是 `one loop per thread` 的落地工具。
- **设计思路**：构造时只记录线程函数；`startLoop()` 启动线程并用 `cond_` 等待新线程把 `loop_` 创建好，返回其指针。这样调用方拿到的 `EventLoop*` 一定是可用且属于该线程的。

### EventLoopThreadPool — [muduo/net/EventLoopThreadPool.h:30](file:///c:/study/muduo/muduo/net/EventLoopThreadPool.h)
- **作用**：IO 线程池，[`TcpServer`](file:///c:/study/muduo/muduo/net/TcpServer.h) 用它把新连接分派到多个 loop 上。
- **设计思路**：`setThreadNum(n)` 后 `start()` 创建 n 个 [`EventLoopThread`](file:///c:/study/muduo/muduo/net/EventLoopThread.h)；`getNextLoop()` 按轮询取下一个 loop（`next_` 自增取模），`getLoopForHash()` 用哈希保证同一 key 落到同一 loop（便于无锁共享状态）。线程数为 0 时退化为使用 baseLoop。

### Callbacks — [muduo/net/Callbacks.h](file:///c:/study/muduo/muduo/net/Callbacks.h)
- **作用**：集中定义网络回调类型：`ConnectionCallback`、`MessageCallback`、`WriteCompleteCallback`、`HighWaterMarkCallback`、`TimerCallback`、`CloseCallback`。
- **设计思路**：统一用 `std::function` + `std::bind`，并用 `_1/_2/_3`（`std::placeholders`）简写；提供 `get_pointer`、`down_pointer_cast` 兼容 `shared_ptr`/`boost::shared_ptr`；给出 `defaultConnectionCallback` 等空实现，避免用户不设置时判空。

### BoilerPlate — [muduo/net/boilerplate.h:22](file:///c:/study/muduo/muduo/net/boilerplate.h)
- **作用**：一个空的 `noncopyable` 类，没有任何成员与功能。
- **设计思路**：模板/示例用途的占位类（复制该头文件即可作为新类的骨架），同时提醒"内含类应继承 `noncopyable`"的约定，不参与任何运行逻辑。

---

## 七、地址与套接字

### InetAddress — [muduo/net/InetAddress.h:32](file:///c:/study/muduo/muduo/net/InetAddress.h)
- **作用**：IPv4/IPv6 地址 + 端口的封装，贯穿 [`Acceptor`](file:///c:/study/muduo/muduo/net/Acceptor.h)、[`TcpConnection`](file:///c:/study/muduo/muduo/net/TcpConnection.h)、[`TcpClient`](file:///c:/study/muduo/muduo/net/TcpClient.h)。
- **设计思路**：内部用 `union { sockaddr_in; sockaddr_in6; }` 兼容两种协议；构造时 `memset` 清零并填 `sin_family/port/addr`；`toIp()`、`toIpPort()` 做"网络序 → 可读字符串"转换；`resolve()` 做域名解析。

### Socket — [muduo/net/Socket.h:34](file:///c:/study/muduo/muduo/net/Socket.h)
- **作用**：socket fd 的 RAII 封装，提供 bind/listen/accept/shutdownWrite 及各类 `setsockopt`。
- **设计思路**：`noncopyable`，析构自动 `close`；所有设置类接口（`setTcpNoDelay`、`setReuseAddr`、`setReusePort`、`setKeepAlive`、`setTcpKeepAlive`）只是 `setsockopt` 的薄封装，失败时 `LOG_SYSERR` 但不中断；`getTcpInfo` 读取内核 TCP 统计（用于性能监控）。

### sockets 命名空间 — [muduo/net/SocketsOps.h:20](file:///c:/study/muduo/muduo/net/SocketsOps.h)
- **作用**：底层 socket 系统调用的统一入口：`createNonblockingOrDie`、`connect`、`bindOrDie`、`listenOrDie`、`accept`、`read/readv/write`、`close`、`shutdownWrite`、`toIpPort`、`fromIpPort`、`sockaddr_cast`、`getLocalAddr/getPeerAddr`、`isSelfConnect`。
- **设计思路**：把"错误处理 + 类型转换"集中起来，上层代码不再重复写 `if (ret < 0) LOG_SYSFATAL`；`accept` 内部循环 `accept4` 并设置 `SOCK_NONBLOCK | SOCK_CLOEXEC`；`sockaddr_cast` 用重载而非 `static_cast`，避免写错类型。

### Endian — [muduo/net/Endian.h](file:///c:/study/muduo/muduo/net/Endian.h)
- **作用**：主机序与网络序（大端）互转：`htobe64/32/16`、`be64toh/32toh/16toh`。
- **设计思路**：优先使用 `__bswap_64` 等内建指令，小端机上用位移合并字节；IPv6 端口等 16 位字段也统一走这层，保证跨平台一致性。

---

## 八、缓冲区与压缩

### Buffer — [muduo/net/Buffer.h:42](file:///c:/study/muduo/muduo/net/Buffer.h)
- **作用**：应用层收发缓冲区，网络字节流与业务消息之间的"中转站"。
- **设计思路**：
  - 内部 `std::vector<char>` 分三段：**prependable（可前插）/ readable（可读）/ writable（可写）**，用 `readerIndex_`、`writerIndex_` 两个下标管理，`retrieve` 只是移动下标，不搬数据。
  - `kCheapPrepend = 8` 预留头部空间，方便协议加长度前缀；`kInitialSize = 1024` 初始容量。
  - `readFd()` 用 `readv` + 栈上 64KB `extrabuf` 实现"一次系统调用读满"，缓冲不够时自动扩容。
  - 提供 `peek/findCRLF/findEOL/retrieveUntil` 便于按行解析文本协议，以及 `readInt32/readInt64/appendInt32` 等网络序整数读写。
  - 继承 `copyable`，但实际使用中通常只作为成员被独占引用。

### ZlibInputStream / ZlibOutputStream — [muduo/net/ZlibStream.h:15](file:///c:/study/muduo/muduo/net/ZlibStream.h)
- **作用**：基于 zlib 的流式压缩/解压，直接读写 `Buffer`。
- **设计思路**：把 `z_stream` 的输入输出都指向 `Buffer` 的 `peek/writable` 区域，`read/zwrite` 内部循环调用 `deflate/inflate` 直到数据耗尽；`Buffer` 写满时自动扩容并重新绑定指针，从而"边收边压/边压边发"。

---

## 九、TCP 连接管理

### Acceptor — [muduo/net/Acceptor.h:30](file:///c:/study/muduo/muduo/net/Acceptor.h)
- **作用**：服务端监听 fd 的包装，负责 `accept` 新连接并回调给 `TcpServer`。
- **设计思路**：
  - 内部 `acceptSocket_` + `acceptChannel_`，`Channel` 只监听可读事件，可读即代表"有新连接"。
  - 提前打开一个空闲 fd `idleFd_`（`/dev/null`），遇到 `EMFILE` 时先关闭它腾出 fd 用于 `accept` 再立刻关闭，避免"fd 耗尽后永远 accept 失败"的惊群/卡死。
  - 回调签名 `NewConnectionCallback(int sockfd, const InetAddress&)`，把"连接建立"与"连接管理"解耦。

### Connector — [muduo/net/Connector.h:28](file:///c:/study/muduo/muduo/net/Connector.h)
- **作用**：客户端主动连接的状态机，负责发起 `connect` 并处理重试。
- **设计思路**：
  - 三态：`kDisconnected`、`kConnecting`、`kConnected`；非阻塞 `connect` 返回 `EINPROGRESS` 时把 `Channel` 设为可写，等待可写事件判断成功/失败。
  - 失败后按 500ms 起步、翻倍、上限 30s 的**指数退避**重试；`enableRetry()` 才启用，避免客户端无脑重连打爆服务端。
  - 继承 `enable_shared_from_this`，因为重试定时器/Channel 回调需要持有自身 `shared_ptr` 保证存活。

### TcpConnection — [muduo/net/TcpConnection.h:41](file:///c:/study/muduo/muduo/net/TcpConnection.h)
- **作用**：一条已建立的 TCP 连接，是用户最常打交道的对象：收数据、发数据、关闭、取地址、挂上下文。
- **设计思路**：
  - 四态：`kDisconnected`、`kConnecting`、`kConnected`、`kDisconnecting`；状态跃迁由 `connectEstablished/connectDestroyed` 控制。
  - 持有 `socket_`、`channel_`、`inputBuffer_`、`outputBuffer_`；`send` 在 loop 线程直接写、跨线程则 `runInLoop` 转发，写不完的部分留在 `outputBuffer_` 等可写事件。
  - **高水位回调**（`HighWaterMarkCallback`）：未发送数据超过阈值时通知上层限流；`WriteCompleteCallback` 在发送缓冲清空时通知恢复。
  - 继承 `enable_shared_from_this`，配合 `Channel::tie()` 保证回调期间对象存活；`setContext` 用 `boost::any` 存任意业务上下文。
  - 关闭走半关闭流程：`shutdown()` → `shutdownWrite` → 对端关闭 → `handleClose` → 回调 `onConnection(DOWN)`。

### TcpServer — [muduo/net/TcpServer.h:33](file:///c:/study/muduo/muduo/net/TcpServer.h)
- **作用**：服务端门面：监听地址、接受连接、把连接分派到 IO 线程、管理连接生命周期。
- **设计思路**：
  - 组合 `Acceptor`（监听）+ [`EventLoopThreadPool`](file:///c:/study/muduo/muduo/net/EventLoopThreadPool.h)（IO 线程）+ `connections_`（`TcpConnectionPtr` 映射）。
  - `setThreadNum(0)` 表示所有连接都在 base loop；`1` 表示新开一个 IO 线程；`N` 表示轮询分派，天然支持 `one loop per thread`。
  - 连接建立时创建 `TcpConnection`、设置回调、`connectEstablished`；断开时从 map 移除并 `connectDestroyed`，引用计数归零即销毁。
  - 用户只需设置 `setConnectionCallback` / `setMessageCallback` / `setWriteCompleteCallback`。

### TcpClient — [muduo/net/TcpClient.h:25](file:///c:/study/muduo/muduo/net/TcpClient.h)
- **作用**：客户端门面：发起连接、管理唯一连接、支持断线重连。
- **设计思路**：内部持 [`Connector`](file:///c:/study/muduo/muduo/net/Connector.h)，`connect()` 启动；连接建立后创建 `TcpConnection` 并回调上层；`enableRetry()` 透传给 `Connector`；`connection()` 加锁返回当前连接（多线程安全）；`disconnect()` 主动断开并停止重连。

---

## 十、HTTP 服务

### HttpRequest — [muduo/net/http/HttpRequest.h:27](file:///c:/study/muduo/muduo/net/http/HttpRequest.h)
- **作用**：HTTP 请求的数据结构：方法、版本、路径、query 参数、headers、body、接收时间。
- **设计思路**：`Method`（GET/POST/HEAD/PUT/DELETE）与 `Version`（HTTP/1.0、1.1）用 `enum`；headers 用 `std::map<string,string>`（大小写不敏感由解析层保证）；提供 `swap()` 便于"解析完成的请求整体移交给业务"，避免大块拷贝。

### HttpResponse — [muduo/net/http/HttpResponse.h:25](file:///c:/study/muduo/muduo/net/http/HttpResponse.h)
- **作用**：HTTP 响应的数据结构：状态码、headers、body，并能序列化到 `Buffer`。
- **设计思路**：`HttpStatusCode` 枚举 + `statusMessage()` 映射；`appendToBuffer()` 按"状态行 + headers + 空行 + body"顺序拼接，`Connection: close` 与 `Content-Length` 由服务器按需补全；同样提供 `swap()`。

### HttpContext — [muduo/net/http/HttpContext.h:25](file:///c:/study/muduo/muduo/net/http/HttpContext.h)
- **作用**：单个连接的 HTTP 解析状态，配合 `Buffer` 做增量解析。
- **设计思路**：状态机 `kExpectRequestLine → kExpectHeaders → kExpectBody → kGotAll`，每次收到数据就推进状态；请求行用 `sscanf` 解析方法与路径，headers 逐行 `findCRLF` + `retrieveUntil`；body 长度由 `Content-Length` 决定，支持"半个包先存着，下个包继续拼"的粘包处理。`reset()` 复用对象处理 keep-alive 的下一个请求。

### HttpServer — [muduo/net/http/HttpServer.h:28](file:///c:/study/muduo/muduo/net/http/HttpServer.h)
- **作用**：极简 HTTP 服务器，基于 `TcpServer` 实现。
- **设计思路**：把 `TcpServer` 的 message 回调接到 [`HttpContext`](file:///c:/study/muduo/muduo/net/http/HttpContext.h) 解析，解析完成后调用用户的 `HttpCallback(const HttpRequest&, HttpResponse*)`；由用户填 [`HttpResponse`](file:///c:/study/muduo/muduo/net/http/HttpResponse.h)，框架负责序列化与回写。不支持长连接以外的复杂特性（无 chunked、无路由），定位是"教学示例级"实现。

---

## 十一、内省与监控

### Inspector — [muduo/net/inspect/Inspector.h:31](file:///c:/study/muduo/muduo/net/inspect/Inspector.h)
- **作用**：内嵌的"运行时诊断服务"，通过一个 TCP 端口用文本命令查询进程状态（类似 `/proc` 的远程版）。
- **设计思路**：维护 `module → command → Callback` 的三级注册表，命令以空格分词；内嵌 [`ProcessInspector`](file:///c:/study/muduo/muduo/net/inspect/ProcessInspector.h)、[`PerformanceInspector`](file:///c:/study/muduo/muduo/net/inspect/PerformanceInspector.h)、[`SystemInspector`](file:///c:/study/muduo/muduo/net/inspect/SystemInspector.h) 三个模块，把 `proc/pid/stat`、性能计数器、系统信息等能力注册成命令；解析与执行分离，方便扩展自定义命令。

### ProcessInspector — [muduo/net/inspect/ProcessInspector.h:21](file:///c:/study/muduo/muduo/net/inspect/ProcessInspector.h)
- **作用**：把 `ProcessInfo` 的能力（pid、fd、线程、CPU、内存、状态）暴露成 inspector 命令。
- **设计思路**：全部是静态成员函数 + `registerCommands()`，命令名短小（`pid`、`fds`、`threads`…），返回纯文本，便于 curl/nc 直接阅读。

### PerformanceInspector — [muduo/net/inspect/PerformanceInspector.h:21](file:///c:/study/muduo/muduo/net/inspect/PerformanceInspector.h)
- **作用**：暴露性能计数器（如自定义指标）的查询与重置。
- **设计思路**：同样以静态命令函数注册，内部用 map 保存计数器，`counters` 命令输出全部、`reset` 清零，适合压测时观察。

### SystemInspector — [muduo/net/inspect/SystemInspector.h:21](file:///c:/study/muduo/muduo/net/inspect/SystemInspector.h)
- **作用**：暴露系统级信息（主机名、内核版本、负载、内存、磁盘等）。
- **设计思路**：读取 `/proc` 与 `uname` 等接口，统一转成文本输出；与 `ProcessInspector` 互补（一个看本进程，一个看整机）。

---

## 十二、Protobuf 编解码与 RPC

### ProtobufCodecLite / ProtobufCodecLiteT — [muduo/net/protobuf/ProtobufCodecLite.h:50](file:///c:/study/muduo/muduo/net/protobuf/ProtobufCodecLite.h)
- **作用**：Protobuf 消息的"自带分隔"编解码器，解决 TCP 粘包/半包问题。
- **设计思路**：
  - 报文格式为 `长度(4B, 含校验) + tag(4B) + protobuf 序列化体 + adler32(4B)`；`prototype_` 用于 `New()` 出具体消息类型。
  - 解码时先看长度够不够，再用 adler32 校验数据完整性，校验失败即为错误包；`tag` 用于区分同一连接上的多种消息（RPC 场景必需）。
  - 模板 `ProtobufCodecLiteT<MSG, TAG, CODEC>` 把消息类型与 tag 编译期绑定，避免运行期 `typeid` 判断；发送端用 `SerializationBuffer`（本质是 `Buffer` + `ZeroCopyOutputStream`）做到"零拷贝直写"。

### BufferOutputStream — [muduo/net/protobuf/BufferStream.h:22](file:///c:/study/muduo/muduo/net/protobuf/BufferStream.h)
- **作用**：把 `Buffer` 适配成 protobuf 的 `google::protobuf::io::ZeroCopyOutputStream`。
- **设计思路**：`Next()` 直接返回 `Buffer` 的可写区指针并推进 `writerIndex`，`BackUp()` 回退未用字节；这样 protobuf 序列化时可以直接写进网络缓冲，省掉"序列化到临时 string 再拷贝"的一次内存拷贝。

### RpcCodec — [muduo/net/protorpc/RpcCodec.h:40](file:///c:/study/muduo/muduo/net/protorpc/RpcCodec.h)
- **作用**：把 [`ProtobufCodecLiteT`](file:///c:/study/muduo/muduo/net/protobuf/ProtobufCodecLite.h) 特化为 RPC 用的编解码器。
- **设计思路**：`typedef ProtobufCodecLiteT<RpcMessage, rpctag> RpcCodec`，固定消息类型为 `RpcMessage`（含 type/id/service/method/request/response/error 字段），固定 tag 为 `rpctag`，从而 RPC 层只关心一条连接上的一问一答。

### RpcChannel — [muduo/net/protorpc/RpcChannel.h:91](file:///c:/study/muduo/muduo/net/protorpc/RpcChannel.h)
- **作用**：protobuf [`RpcChannel`](file:///c:/study/muduo/muduo/net/protorpc/RpcChannel.h) 的客户端实现：把"调用远端方法"变成"发一个 RpcMessage 并等回包"。
- **设计思路**：
  - `outstandings_`（`id → {done, response}`）记录未完成请求，`id_` 自增分配请求号。
  - `CallMethod()` 序列化请求、编码发送；收到响应后按 id 找回 `done` 并调用（把结果填进 response，设置 errorCode）。
  - `doneCallback` 在连接断开时把所有未完成请求以错误完成，避免调用方永久阻塞。
  - 内部有 `mutex_`，因为 `CallMethod` 可能来自业务线程，而回包在 IO 线程。

### RpcServer — [muduo/net/protorpc/RpcServer.h:29](file:///c:/study/muduo/muduo/net/protorpc/RpcServer.h)
- **作用**：RPC 服务端：注册 service，按 `service.full_name()` + method 索引分发请求。
- **设计思路**：`services_` 是 `full_name → Service*` 的 map；收到 `RpcMessage` 后按名字找 service、按 method 名找 `MethodDescriptor`，构造 `RpcChannel` 作为响应通道，调用 `service->CallMethod()`；`done` 回调里把 response 发回对端。错误（方法不存在、参数非法）统一以 `error` 字段回传。

### google-inl.h 辅助函数 — [muduo/net/protorpc/google-inl.h](file:///c:/study/muduo/muduo/net/protorpc/google-inl.h)
- **作用**：`ByteSizeConsistencyError`、`InitializationErrorMessage` 等 protobuf 内部校验/报错工具。
- **设计思路**：把 protobuf 官方实现里"字节数一致性校验""必填字段缺失时报错"的逻辑抽出来复用，避免直接依赖 protobuf 的内部头文件。

---

## 十三、示例程序中的类

> 示例代码是"如何用 muduo 写业务"的范本，类多为薄封装，重点看它们如何组合基础组件。

### 13.1 入门示例（simple / netty / asio tutorial）
- **EchoServer**（[`examples/simple/echo/echo.h`](file:///c:/study/muduo/examples/simple/echo/echo.h)）：包一层 `TcpServer`，在 `onMessage` 里 `conn->send(buf)` 原样回显。设计思路是"最小可用服务端"，用来验证连接与收发流程。
- **DiscardServer**（[`examples/simple/discard/discard.h`](file:///c:/study/muduo/examples/simple/discard/discard.h)）：只收不回，用于测吞吐；**DaytimeServer**（[`daytime.h`](file:///c:/study/muduo/examples/simple/daytime/daytime.h)）、**TimeServer**（[`time.h`](file:///c:/study/muduo/examples/simple/time/time.h)）、**ChargenServer**（[`chargen.h`](file:///c:/study/muduo/examples/simple/chargen/chargen.h)）分别是"连上即写时间/写字符流"的经典 RFC 示例，演示"由服务端主动 send + 主动 shutdown"。
- **TimeClient / ChargenClient**（`examples/simple/timeclient`、`chargenclient`）：配套客户端，演示 `TcpClient` 的基本用法。
- **DiscardServer / DiscardClient / EchoServer / EchoClient**（`examples/netty/*`）：netty 示例的 muduo 版对照实现，用 `TcpServer`/`TcpClient` 复刻同样的语义，便于横向比较两种框架的 API 风格；**UptimeClient**（[`netty/uptime/uptime.cc`](file:///c:/study/muduo/examples/netty/uptime/uptime.cc)）演示断线重连。
- **Printer**（`examples/asio/tutorial/timer4~timer6/timer.cc`）：演示 `runAfter/runEvery` 定时器的递进用法，是理解 `EventLoop` 定时器的最小例子。

### 13.2 聊天
- **ChatServer / ChatClient**（`examples/asio/chat/*`）：维护 `TcpConnectionPtr` 集合，收到消息后广播给所有连接；`LengthHeaderCodec`（[`examples/asio/chat/codec.h`](file:///c:/study/muduo/examples/asio/chat/codec.h)）用 4 字节长度前缀切分消息，解决粘包。
- **PubSubClient / Topic / PubSubServer**（[`examples/hub/pubsub.h`](file:///c:/study/muduo/examples/hub/pubsub.h)、[`hub/hub.cc`](file:///c:/study/muduo/examples/hub/hub.cc)）：基于 topic 的发布订阅。`PubSubClient` 封装 `TcpClient` + `subscribe/publish`；`Topic` 维护订阅者集合与消息分发；`Hub` 进程负责路由，体现"接入层与逻辑层分离"。

### 13.3 文件传输
- **filetransfer 示例**（[`examples/filetransfer/download.cc`](file:///c:/study/muduo/examples/filetransfer/download.cc)、[`download2.cc`](file:///c:/study/muduo/examples/filetransfer/download2.cc)、[`download3.cc`](file:///c:/study/muduo/examples/filetransfer/download3.cc)）：**过程式代码，没有类**。三个文件是同一功能的递进写法（朴素 → 带高水位限流 → 带断点/校验），展示"大块数据流式收发 + 背压"的演进过程，适合对照阅读。
- **Downloader / Piece**（[`examples/curl/download.cc`](file:///c:/study/muduo/examples/curl/download.cc)）：基于 libcurl 的下载器，`Piece` 表示文件分片，`Downloader` 负责调度与落盘。

### 13.4 压测与统计
- **SudokuSolver / SudokuServer / SudokuClient / SudokuLoadtest**（`examples/sudoku/*`）：数独求解服务。`server_basic/multiloop/hybrid/threadpool/prod` 五种服务端写法逐级演进，其中 [`server_hybrid.cc`](file:///c:/study/muduo/examples/sudoku/server_hybrid.cc)（IO 线程 + 计算线程池）、[`server_threadpool.cc`](file:///c:/study/muduo/examples/sudoku/server_threadpool.cc)、[`server_prod.cc`](file:///c:/study/muduo/examples/sudoku/server_prod.cc) 是"IO 与业务分离"的典型范本，最值得精读；[`batch.cc`](file:///c:/study/muduo/examples/sudoku/batch.cc)/[`pipeline.cc`](file:///c:/study/muduo/examples/sudoku/pipeline.cc)/`loadtest.cc` 是三种压测客户端（批量、流水线、混合负载）。
- **SudokuStat**（[`examples/sudoku/stat.h`](file:///c:/study/muduo/examples/sudoku/stat.h)）：用 60 秒的 `boost::circular_buffer` 做滑动窗口统计（QPS、延迟分位数），无锁读、加锁写。
- **Percentile**（[`examples/sudoku/percentile.h`](file:///c:/study/muduo/examples/sudoku/percentile.h)）：对延迟样本排序后取 min/max/avg/median/p90/p99，可写文件，用于压测报告。
- **Session / Client**（[`examples/pingpong/client.cc`](file:///c:/study/muduo/examples/pingpong/client.cc)）：`Client` 管理多个 `Session`，每个 `Session` 持一个 `TcpClient`，用 `AtomicInt32` 统计连接数、用 [`CountDownLatch`](file:///c:/study/muduo/muduo/base/CountDownLatch.h)/`EventLoopThreadPool` 协调，是"多连接压测客户端"的模板。
- **MultiplexServer / DemuxServer / Entry**（`examples/multiplexer/*`）：多路复用代理。`MultiplexServer` 用 `3 字节头（长度+连接 id）`把多个客户端连接复用到一条后端连接上；`Entry`/`DemuxServer` 是解复用端。展示"连接 id 映射 + 协议头设计"。
- **BackendSession / Balancer**（[`examples/protobuf/rpcbalancer/balancer.cc`](file:///c:/study/muduo/examples/protobuf/rpcbalancer/balancer.cc)、[`balancer_raw.cc`](file:///c:/study/muduo/examples/protobuf/rpcbalancer/balancer_raw.cc)）：RPC 后端会话管理与负载均衡选择。`balancer.cc` 用 `ProtobufDispatcher` 按消息类型分发，[`balancer_raw.cc`](file:///c:/study/muduo/examples/protobuf/rpcbalancer/balancer_raw.cc) 用原始 `Buffer` 手工切包，对照展示"用 codec"与"手写协议"的差别。
- **TtcpServerConnection / Context / Options**（`examples/ace/ttcp/*`）：ttcp 吞吐测试的 muduo 实现，[`common.h`](file:///c:/study/muduo/examples/ace/ttcp/common.h) 定义 `SessionMessage`/`PayloadMessage` 与命令行解析，`Context` 保存单连接传输状态。

### 13.5 缓存（memcached 协议）
- **Item**（[`examples/memcached/server/Item.h`](file:///c:/study/muduo/examples/memcached/server/Item.h)）：不可变的缓存项（key/value/cas/hash/flags/过期策略 `UpdatePolicy`），构造后不改，靠 `shared_ptr` 共享，天然线程安全。
- **Session**（[`examples/memcached/server/Session.h`](file:///c:/study/muduo/examples/memcached/server/Session.h)）：单连接协议状态机 `kNewCommand → kReceiveValue → kDiscardValue`，用 `boost::tokenizer` 切分命令；大 value 分多次收，先落 `item_` 再提交。
- **MemcacheServer**（[`examples/memcached/server/MemcacheServer.h`](file:///c:/study/muduo/examples/memcached/server/MemcacheServer.h)）：4096 个 shard（`MapWithLock`）+ 自定义 `Hash`/`Equal`，用分片锁把并发冲突降到最低，是"高并发哈希表"的经典手法。

### 13.6 单词计数（分布式）
- **WordCountReceiver**（[`examples/wordcount/receiver.cc`](file:///c:/study/muduo/examples/wordcount/receiver.cc)）：接收各 sender 的分片结果，按 `word\tcount\r\n` 解析累加，所有 sender 断开后落盘 `shard` 文件并退出。
- **SendThrottler**（[`examples/wordcount/hasher.cc`](file:///c:/study/muduo/examples/wordcount/hasher.cc)）：单条到 receiver 的连接，用 `HighWaterMarkCallback` + [`Condition`](file:///c:/study/muduo/muduo/base/Condition.h) 实现**发送限流**（拥塞时阻塞生产者），是本库"背压"的最佳示例。
- **WordCountSender**（[`examples/wordcount/hasher.cc`](file:///c:/study/muduo/examples/wordcount/hasher.cc)）：按 `hash(word) % buckets` 把词分发到多个 receiver，实现分片。
- **WordCountMap**（[`examples/wordcount/hash.h`](file:///c:/study/muduo/examples/wordcount/hash.h)）：`unordered_map` 的薄类型别名，统一类型便于替换实现。

### 13.7 FastCGI / DNS / curl
- **FastCgiCodec**（[`examples/fastcgi/fastcgi.h`](file:///c:/study/muduo/examples/fastcgi/fastcgi.h)）：解析 FastCGI 记录（`RecordHeader` + params + stdin），把 Nginx 转发的请求还原成 HTTP 语义。
- **Resolver / QueryData / ChannelList**（[`examples/cdns/Resolver.h`](file:///c:/study/muduo/examples/cdns/Resolver.h)）：封装 c-ares 异步 DNS，把 ares 的 socket 与定时器接入 `EventLoop`，实现"非阻塞域名解析"。
- **Request / Curl**（[`examples/curl/Curl.h`](file:///c:/study/muduo/examples/curl/Curl.h)）：`Request` 封装 `curl_easy` 并把其 socket/fd 注册成 `Channel`；`Curl` 用 `curl_multi` + 定时器驱动，把 libcurl 的事件循环"嫁接"到 muduo 上。

### 13.8 其他实用示例
- **Tunnel**（[`examples/socks4a/tunnel.h`](file:///c:/study/muduo/examples/socks4a/tunnel.h)）：双向转发（客户端 ↔ 目标），用弱引用回调 + 高水位控制内存，是"socks4a 代理"的核心。
- **Entry / Bucket**（[`examples/idleconnection/echo.h`](file:///c:/study/muduo/examples/idleconnection/echo.h)）：**时间轮**踢掉空闲连接，`boost::circular_buffer<Bucket>` 每桶一个连接集合，`Entry` 持 `weak_ptr` 并在析构时 `shutdown`，实现 O(1) 的空闲检测。
- **EchoServer**（[`examples/idleconnection/sortedlist.cc`](file:///c:/study/muduo/examples/idleconnection/sortedlist.cc)、[`examples/maxconnection/echo.h`](file:///c:/study/muduo/examples/maxconnection/echo.h)）：同名不同用法的变体。前者把连接放进 `std::list<WeakTcpConnectionPtr>`，每收到消息就 `splice` 到尾部，使链表按"最近活跃时间"有序；定时器每秒从头部扫描，超时者 `shutdown` 并 `forceCloseWithDelay`，`weak_ptr` 失效则直接删除节点。后者演示"限制最大连接数"（构造参数 `maxConnections`），超过阈值直接拒绝，是容量保护的最小实现。
- **Plot**（[`examples/procmon/plot.h`](file:///c:/study/muduo/examples/procmon/plot.h)）：用 GD 库把 CPU/内存曲线画成 PNG，`Procmon`（[`procmon.cc`](file:///c:/study/muduo/examples/procmon/procmon.cc)）负责采样，是"用 HTTP 输出图片监控"的示例。
- **ProtobufCodec / ProtobufDispatcher / ProtobufDispatcherLite**（[`examples/protobuf/codec/codec.h`](file:///c:/study/muduo/examples/protobuf/codec/codec.h)、[`dispatcher.h`](file:///c:/study/muduo/examples/protobuf/codec/dispatcher.h)、[`dispatcher_lite.h`](file:///c:/study/muduo/examples/protobuf/codec/dispatcher_lite.h)）：示例级的 protobuf 编解码与"按消息类型分发"机制。`ProtobufDispatcher` 内部维护 `typeid → Callback` 映射，`CallbackT<MessageType>` 负责把基类消息 `down_cast` 成具体类型再调用用户回调，是 muduo 风格"消息驱动"的典型写法。
- **Protobuf 示例**（`examples/protobuf/codec/*`、`rpc/*`、`resolver/*`、`rpcbench/*`）：`QueryServer`/`QueryClient` 演示 `ProtobufCodec` 的用法；`SudokuServiceImpl`/`RpcClient` 演示 [`RpcServer`](file:///c:/study/muduo/muduo/net/protorpc/RpcServer.h)/`RpcChannel`；`ResolverServiceImpl` 演示"服务端把 RPC 与异步 DNS 结合"；`rpcbench` 是 RPC 性能测试。
- **日志上报**（`examples/ace/logging/*`）：`LogServer`/`LogClient`/`Session` 与 `LogRecord`（protobuf）配合，演示"多客户端把日志上报到中心服务并落盘"。
- **其他对照示例**：[`examples/roundtrip/roundtrip.cc`](file:///c:/study/muduo/examples/roundtrip/roundtrip.cc)（TCP 往返延迟测量，过程式）、[`roundtrip_udp.cc`](file:///c:/study/muduo/examples/roundtrip/roundtrip_udp.cc)（UDP 版）、[`examples/shorturl/shorturl.cc`](file:///c:/study/muduo/examples/shorturl/shorturl.cc)（短链服务雏形）、`examples/twisted/finger01~07.cc`（对照 Python Twisted 的 finger 服务，逐级展示回调式写法）、`examples/zeromq/*`（与 ZeroMQ 的性能对照）。这些以过程式代码为主，用于横向比较，不必逐行精读。

---

## 十四、contrib 扩展

### ThriftServer — [contrib/thrift/ThriftServer.h:22](file:///c:/study/muduo/contrib/thrift/ThriftServer.h)
- **作用**：把 Apache Thrift 的服务端"嫁接"到 muduo 上。
- **设计思路**：继承 Thrift 的 `TServer`，内部持 `TcpServer` + 业务 [`ThreadPool`](file:///c:/study/muduo/muduo/base/ThreadPool.h) + `conns_`；IO 线程只负责收发，解包后的调用丢进线程池执行，天然符合 Thrift 的 `TThreadPoolServer` 语义但性能更好。

### ThriftConnection — [contrib/thrift/ThriftConnection.h:22](file:///c:/study/muduo/contrib/thrift/ThriftConnection.h)
- **作用**：单条 Thrift 连接的解码状态。
- **设计思路**：状态机 `kExpectFrameSize → kExpectFrame`，先读 4 字节帧长再读整帧；用 `TMemoryBuffer` 包住帧数据，交给 `TProtocol` 反序列化；发送时先用 `TMemoryBuffer` 序列化再补帧长，保证与 Thrift 原生协议兼容。

### Hiredis — [contrib/hiredis/Hiredis.h:26](file:///c:/study/muduo/contrib/hiredis/Hiredis.h)
- **作用**：把 hiredis 的异步 Redis 客户端接入 muduo 事件循环。
- **设计思路**：`redisAsyncContext` 的读写 fd 注册成 `Channel`，`redisAsyncSetConnectCallback/DisconnectCallback` 回调里做状态同步；提供 `command`/`commandArgv` 封装，`RedisReply` 负责 reply 的 RAII 释放。核心是"把第三方库的 fd 与回调转成 muduo 的 Channel 与回调"。

---

## 十五、整体设计思想

1. **Reactor 模型**：`EventLoop` 是调度中心，`Poller`（epoll/poll）负责等待事件，`Channel` 负责"fd + 事件 + 回调"的绑定与分发。所有 IO 都是非阻塞 + 事件驱动，没有"一个连接一个线程"的开销。

2. **one loop per thread**：每个 IO 线程有且仅有一个 `EventLoop`，连接固定归属某个 loop，因此单个连接上的回调**无需加锁**；跨线程只通过 `runInLoop/queueInLoop` 投递任务，把并发问题收敛到"任务队列 + eventfd 唤醒"两处。

3. **生命周期管理**：`TcpConnection` 用 `shared_ptr` 管理，`Channel::tie()` 持 `weak_ptr` 防止"回调中析构自己"；[`WeakCallback`](file:///c:/study/muduo/muduo/base/WeakCallback.h) 让定时器/异步回调能安全地"对象没了就放弃"；`enable_shared_from_this` 保证回调期间对象存活。

4. **回调即接口**：[`Callbacks.h`](file:///c:/study/muduo/muduo/net/Callbacks.h) 统一了所有回调类型（`std::function` + `std::bind`），用户只需注册回调，不需要继承框架类（除了 `Poller` 这类需要多态的扩展点）。

5. **缓冲与背压**：`Buffer` 的三段式设计让读写都是下标移动；`HighWaterMarkCallback` + `WriteCompleteCallback` 构成完整的背压机制（[`wordcount/hasher.cc`](file:///c:/study/muduo/examples/wordcount/hasher.cc) 是最佳示例）。

6. **日志双缓冲**：`AsyncLogging` 前端只写内存、后端批量落盘，把日志对网络线程的延迟影响降到最低；[`FixedBuffer`](file:///c:/study/muduo/muduo/base/LogStream.h) + 自实现整数转换进一步压低单条日志成本。

7. **可观测性**：[`Inspector`](file:///c:/study/muduo/muduo/net/inspect/Inspector.h) 把进程/性能/系统信息做成文本命令服务，`ProcessInfo` 统一读取 `/proc`，让线上问题可以"不重启、直接查"。

8. **教学优先**：`examples` 从 echo 到 RPC、代理、压测、缓存，每个示例只演示一个主题，且都附带"朴素版 vs 优化版"（如 [`server_prod.cc`](file:///c:/study/muduo/examples/sudoku/server_prod.cc)、[`balancer_raw.cc`](file:///c:/study/muduo/examples/protobuf/rpcbalancer/balancer_raw.cc)），非常适合按主题逐个精读。

---

> 备注：仓库根目录的 `clangd_stubs/` 是为 Windows + clangd 代码跳转生成的**桩头文件目录**（模拟 Linux/Boost/Protobuf 头文件），只服务于 IDE 索引，**不参与实际编译**，阅读源码时可忽略。