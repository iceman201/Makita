#include <cstdlib>
#include <chrono>
#include <thread>

#define ALWAYSINLINE inline __attribute__ ((always_inline))

#define PACKED __attribute__((packed))

#define static_global           static
#define static_local            static
#define static_class_function   static
#define static_class_data       static
#define static_function         static
#define static_const            static const
#define static_constexpr        static constexpr

#define ZERO_POD(x)                   memset((x), 0, sizeof(*(x)))
#define ZERO_POD_ARRAY(x, array_size) memset((x), 0, (array_size) * sizeof(*(x)))

#define COPY_POD(dst, src)            memcpy(&(dst), &(src), sizeof(dst))

#define UNUSED_PARAMETER(x) (void(x))

#define VALID_INDEX(index, count) ((index) >= (0) && (index) < (count))

#define ODD(n) ((n) & 1)
#define EVEN(n) (!ODD(n))

#define IS_POWER_OF_TWO_OR_ZERO(value) (((value) & ((value) - 1)) == 0) // assumes unsigned
#define IS_POWER_OF_TWO(value) (IS_POWER_OF_TWO_OR_ZERO(value) && (value) != 0)
#define ROUND_DOWN_TO_POWER_OF_TWO(value, power_of_two) ((value) & ~((power_of_two) - 1))
#define ROUND_UP_TO_POWER_OF_TWO(value, power_of_two) ROUND_DOWN_TO_POWER_OF_TWO((value) + ((power_of_two) - 1), \
    (power_of_two))
#define FLAG(b) (((uint64_t) 1) << (b))
#define FLAG_RANGE(b0, b1) ((FLAG((b1) + 1 - (b0)) - 1) << (b0))
#define MASK(n) ((((uint64_t)1 << (n)) - 1))

#define TEST_BIT(f, b) (((f) & FLAG(b)) != 0)
#define TEST_BIT_RANGE(f, b0, b1) (((f) & FLAG_RANGE(b0, b1)) != 0)
#define SWAP_BIT(f, b) ((f) ^= FLAG(b))
#define SET_MASK(f, m, v) ((v) ? ((f) |= (m)) : ((f) &= ~(m)))
#define SET_BIT(f, b, v) SET_MASK(f, FLAG(b), v)

// A pointer safe alternative to sizeof(array) / sizeof((array)[0]
template <typename T, size_t N>
constexpr size_t NUMBEROF(const T(&)[N]) { return N; }

#define DISALLOW_COPY_AND_ASSIGN(c_class)                    \
    c_class(const c_class &source) = delete;                                         \
    c_class &operator=(const c_class &source) = delete;

#define DEFAULT_MOVE_CONSTRUCTOR(c_class) \
    c_class(c_class &&) = default

#define SAFE_DELETE(x) \
    if (x != 0) { \
        delete x; \
        x = 0; \
    }

#define SAFE_RELEASE_AND_DELETE(x) \
    if (x != 0) { \
        x->release(); \
        delete x; \
        x = 0; \
    }

#define SAFE_FREE(x) \
    if (x != 0) { \
        free(x); \
        x = 0; \
    }

#define SAFE_DELETE_ARRAY(x) \
    if (x != 0) { \
        delete [] x; \
        x = 0; \
    }

#define EMPTY_STD_VECTOR(x) \
    while (x.empty() == false) { \
        delete x.back(); \
        x.pop_back(); \
    }

#define EMPTY_STD_LIST(x) \
    while (x.empty() == false) { \
        delete x.back(); \
        x.pop_back(); \
    }

#define BREAK_POINT_HELPER do { static_local int counter; counter++; } while (0)
#define CRASH_NOW do { static_local int * k; (*k)++; } while (0)

#define STATIC_ASSERT(x) static_assert((x), # x)

#define unreachable() mr_assert(false)
#define reachable()

#define mr_assert(e) do { \
    if (!(e)) { __failed_assertion_handler (#e, __FILE__, __LINE__); } \
} while(0)
#define __failed_assertion_handler(failed, file, line) do {\
    output_message3(_output_category_default, _output_level_severe, "%s-%d: FAILED assertion!!! (%s)", file, line, failed); \
    if (!PUBLIC_RELEASE) \
    { \
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); \
         \
        if (INTERNAL_DEBUG) \
        { \
            abort(); \
        } \
    } \
    else \
    { \
        /* good luck! */ \
    } \
} while(0)

#ifdef __OBJC__

#define THIS_METHOD NSStringFromSelector(_cmd)

/**
 *  Safely use self inside blocks without introducing reference cycles.
 *  Inpired by @weakify and @strongify from libextobjc / extobjc / EXTScope.h
 *
 *  @author arrix
 *
 *  WEAK_SELF defines __weak weakSelf
 *
 *  STRONG_SELF should only be used inside blocks. It shadows self by a strong
 *  variable initialized to weakSelf. Which means
 *  1. The block does not hold strong reference to self before or after execution.
 *  2. If self is alive when the block enters, it remains alive during the block execution.
 *  2. If self is released before the block executes, self inside the block is nil.
 *
 *  e.g.
   @property (strong, nonatomic) NSString* name;
   @property (copy, nonatomic) void (^selfReport)();

   - (void)setup
   {
     WEAK_SELF;
     self.name = @"FOO";

     self.selfReport = ^{
         STRONG_SELF_OR_RETURN;
         NSLog(@"%@", self ? self->_name : @"self is gone");
     };
   }
 */
#define WEAK_SELF \
    __weak __typeof(self) weakSelf = self;

// Use STRONG_SELF_UNSAFE    if the code is expected to run when self == nil. Be safe.
// Use STRONG_SELF_OR_RETURN if the code may run but should not continue when self == nil. Early return included.
// Use STRONG_SELF_REQUIRED  if the code must run and self must not be nil. Assertion included.

#define STRONG_SELF_UNSAFE \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Wshadow\"") \
    __typeof(self) self = weakSelf; \
    _Pragma("clang diagnostic pop")

#define STRONG_SELF_OR_RETURN STRONG_SELF_UNSAFE; if (!self) return /* left blank so that we can return a custom value */
#define STRONG_SELF_REQUIRED STRONG_SELF_UNSAFE; mr_assert(self);

#endif

#define GET_SINGLETON_DECL(klass) static_class_function klass * get_singleton()

#ifdef __APPLE__

#include <dispatch/dispatch.h>

#define GET_SINGLETON_IMPL(klass, klass_impl) klass * klass::get_singleton() \
    { \
        static_local dispatch_once_t onceToken; \
        static_local klass          *instance; \
        dispatch_once(&onceToken, ^ { \
                instance = new klass_impl(); \
            }); \
        return instance; \
    }
#else

// A not very strict DCLP implementation
#define GET_SINGLETON_IMPL(klass, klass_impl) klass * klass::get_singleton() \
    { \
        static_local std::atomic<klass *> instance; \
        static_local std::mutex mutex; \
                \
        klass * tmp = instance.load(std::memory_order_relaxed); \
        std::atomic_thread_fence(std::memory_order_acquire); \
        if (nullptr == tmp) \
        { \
            std::lock_guard<std::mutex> lock(mutex); \
            tmp = instance.load(std::memory_order_relaxed); \
            if (nullptr == tmp) \
            { \
                tmp = new klass_impl(); \
                std::atomic_thread_fence(std::memory_order_release); \
                instance.store(tmp, std::memory_order_relaxed); \
            } \
        } \
        return tmp; \
    }
#endif

#define CPP_INSTANCE_ALIVE_SHARED_BOOL_DECL             std::shared_ptr<bool> _instance_alive = std::make_shared<bool>(true)
#define CPP_INSTANCE_ALIVE_SHARED_BOOL_DESCTRUCTOR      *_instance_alive = false
#define CPP_INSTANCE_ALIVE_SHARED_BOOL_TRANSFER         std::shared_ptr<bool> instance_still_alive = _instance_alive
#define CPP_INSTANCE_ALIVE_SHARED_BOOL_LAMBDA_CAPTURE   instance_still_alive
#define CPP_INSTANCE_ALIVE_SHARED_BOOL_LAMBDA_VAR       (*instance_still_alive)

#endif
