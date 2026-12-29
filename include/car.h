#pragma once
#include <string>
#include <tuple>
namespace adas
{
    struct Pose
    {
        int x;
        int y;
        char heading;
    };

    // 车型：不同车型的指令语义不同（见大作业要求）
    enum class CarType
    {
        Normal,
        Bus,
        SportsCar
    };

    class Executor
    {
    public:
        static Executor *NewExecutor(const Pose &pose = {0, 0, 'N'},
                                     CarType type = CarType::Normal) noexcept;
        Executor() = default;
        virtual ~Executor() = default;
        Executor(const Executor &) = delete;
        Executor &operator=(const Executor &) = delete;
        virtual void Execute(const std::string &command) noexcept = 0;
        virtual Pose Query() const noexcept = 0;
    };
}
