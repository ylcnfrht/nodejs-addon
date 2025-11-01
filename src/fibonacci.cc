#include <napi.h>

// ---------------- Sync ----------------
long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n-1) + fibonacci(n-2);
}

Napi::Value FibonacciSync(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    int n = info[0].As<Napi::Number>().Int32Value();
    return Napi::Number::New(env, fibonacci(n));
}

// ---------------- Async ----------------
class FibonacciWorker : public Napi::AsyncWorker {
public:
    FibonacciWorker(Napi::Function& callback, int n) : Napi::AsyncWorker(callback), n_(n), result_(0) {}
    void Execute() override { result_ = fibonacci(n_); }
    void OnOK() override { Callback().Call({Env().Null(), Napi::Number::New(Env(), result_)}); }
private:
    int n_;
    long long result_;
};

Napi::Value FibonacciAsync(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    int n = info[0].As<Napi::Number>().Int32Value();
    Napi::Function cb = info[1].As<Napi::Function>();
    FibonacciWorker* worker = new FibonacciWorker(cb, n);
    worker->Queue();
    return env.Undefined();
}

// ---------------- Module Init ----------------
Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set("FibonacciSync", Napi::Function::New(env, FibonacciSync));
    exports.Set("FibonacciAsync", Napi::Function::New(env, FibonacciAsync));
    return exports;
}

NODE_API_MODULE(fibonacci, Init)
