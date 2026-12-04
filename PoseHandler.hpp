#pragma once

#include "car.h"

namespace adas
{
    // 只负责“车的数据和动作”：位置、朝向、加速状态
    // 对外仍然是 Pose（heading 是字符），内部把朝向抽象成 0~3 的编号
    class PoseHandler
    {
    public:
        explicit PoseHandler(const Pose &pose) noexcept;
        ~PoseHandler() noexcept = default;

        void Move() noexcept;
        void TurnLeft() noexcept;
        void TurnRight() noexcept;
        void Fast() noexcept;          // 切换加速开关
        bool IsFast() const noexcept;  // 查询当前是否加速
        Pose Query() const noexcept;   // 对外汇报当前位置

    private:
        int m_x{0};
        int m_y{0};
        int m_heading{0};              // 0=N 1=E 2=S 3=W（顺时针）
        bool m_speed{false};
    };
}
