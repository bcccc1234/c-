#pragma once

#include "car.h"

namespace adas
{
    // 只负责“车的数据和动作”：位置、朝向、加速、倒车
    // 对外仍然是 Pose（heading 是字符），内部把朝向抽象成 0~3 的编号
    class PoseHandler final
    {
    public:
        explicit PoseHandler(const Pose &pose) noexcept;
        ~PoseHandler() noexcept = default;

        void Forward(int steps = 1) noexcept;    // 朝当前方向前进 steps 格
        void Backward(int steps = 1) noexcept;   // 朝当前方向后退 steps 格
        void TurnLeft() noexcept;
        void TurnRight() noexcept;
        void Fast() noexcept;                    // 切换加速开关
        void Reverse() noexcept;                 // 切换倒车开关
        bool IsFast() const noexcept;
        bool IsReverse() const noexcept;
        Pose Query() const noexcept;

    private:
        int m_x{0};
        int m_y{0};
        int m_heading{0};                        // 0=N 1=E 2=S 3=W（顺时针）
        bool m_speed{false};
        bool m_reverse{false};
    };
}
