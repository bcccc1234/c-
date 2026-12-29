#pragma once

namespace adas
{
    // 通用单体类模板：T 全程序只创建一个实例，懒加载且线程安全（C++11 起）
    template <typename T>
    class Singleton final
    {
    public:
        static T &Instance() noexcept
        {
            static T instance;
            return instance;
        }

        Singleton(const Singleton &) = delete;
        Singleton &operator=(const Singleton &) = delete;

    private:
        Singleton() noexcept = default;
        ~Singleton() noexcept = default;
    };
}
