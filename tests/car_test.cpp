#include <gtest/gtest.h>

#include <memory>
#include <tuple>

#include "car.h"

namespace adas {

// 为 Pose 定义 ==，让 ASSERT_EQ 能直接比较两个 Pose（PPT 第 42 页）
bool operator==(const Pose& lhs, const Pose& rhs)
{
    return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
}

TEST(ExecutorTest, should_return_init_pose_when_without_command)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    // then
    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_default_pose_when_without_init_and_command)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor());

    // when
    // then
    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_x_plus_1_given_command_is_M_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("M");

    const Pose target({1, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_x_minus_1_given_command_is_M_and_facing_is_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));

    executor->Execute("M");

    const Pose target({-1, 0, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_y_plus_1_given_command_is_M_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("M");

    const Pose target({0, 1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_y_minus_1_given_command_is_M_and_facing_is_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));

    executor->Execute("M");

    const Pose target({0, -1, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_N_given_command_is_L_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("L");

    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_W_given_command_is_L_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("L");

    const Pose target({0, 0, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_S_given_command_is_L_and_facing_is_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));

    executor->Execute("L");

    const Pose target({0, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_E_given_command_is_L_and_facing_is_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));

    executor->Execute("L");

    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_S_given_command_is_R_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("R");

    const Pose target({0, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_N_given_command_is_R_and_facing_is_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));

    executor->Execute("R");

    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_E_given_command_is_R_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("R");

    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_W_given_command_is_R_and_facing_is_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));

    executor->Execute("R");

    const Pose target({0, 0, 'W'});
    ASSERT_EQ(target, executor->Query());
}

// ---------------- 以下是组合 / 边界 / 隔离类用例 ----------------

TEST(ExecutorTest, should_return_pose_given_mixed_commands)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({2, 5, 'N'}));

    executor->Execute("MMLMMR");

    const Pose target({0, 7, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_ignore_empty_command)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({3, 4, 'S'}));

    executor->Execute("");

    const Pose target({3, 4, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_accumulate_state_across_multiple_execute_calls)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("MM");
    executor->Execute("L");
    executor->Execute("MM");

    const Pose target({2, 2, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_E_given_four_L)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("LLLL");

    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_facing_E_given_four_R)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("RRRR");

    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_origin_given_four_square_turns)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("LMLMLMLM");

    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_origin_given_closed_rectangle)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("MMLMMLMMLMML");

    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_be_independent_between_two_executors)
{
    std::unique_ptr<Executor> a(Executor::NewExecutor({0, 0, 'N'}));
    std::unique_ptr<Executor> b(Executor::NewExecutor({10, 10, 'S'}));

    a->Execute("M");
    b->Execute("M");

    ASSERT_EQ(Pose({0, 1, 'N'}), a->Query());
    ASSERT_EQ(Pose({10, 9, 'S'}), b->Query());
}

TEST(ExecutorTest, should_support_negative_coordinates)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({-5, -7, 'W'}));

    executor->Execute("MM");

    const Pose target({-7, -7, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_same_pose_given_query_multiple_times)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({1, 1, 'E'}));

    executor->Execute("MML");

    ASSERT_EQ(executor->Query(), executor->Query());
}

TEST(ExecutorTest, should_return_y_plus_100_given_100_times_M)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute(std::string(100, 'M'));

    const Pose target({0, 100, 'N'});
    ASSERT_EQ(target, executor->Query());
}

// ---------------- 以下是 F（加速）指令的用例 ----------------

TEST(ExecutorTest, should_return_y_plus_2_given_command_is_FM_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("FM");

    const Pose target({0, 2, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_keep_fast_state_across_multiple_execute_calls)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("M");   // 普通状态：走 1 格
    executor->Execute("F");   // 打开加速
    executor->Execute("M");   // 加速状态：走 2 格

    const Pose target({0, 3, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_turn_fast_off_given_FMF)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("FMF");  // 开 → 走 2 格 → 关
    executor->Execute("M");    // 已恢复正常，只走 1 格

    const Pose target({0, 3, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_return_same_pose_given_command_is_F_only)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({2, 3, 'W'}));

    executor->Execute("F");

    const Pose target({2, 3, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_move_then_turn_left_given_command_is_FL)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("FL");

    const Pose target({0, 1, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTest, should_move_then_turn_right_given_command_is_FR)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("FR");

    const Pose target({0, 1, 'E'});
    ASSERT_EQ(target, executor->Query());
}

// ---------------- 以下是 B（倒车）指令的用例 ----------------

TEST(ExecutorReverseTest, should_return_x_minus_1_given_BM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BM");

    const Pose target({-1, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_facing_S_given_BL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BL");

    const Pose target({0, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_facing_N_given_BR_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BR");

    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_x_minus_2_given_BFM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BFM");

    const Pose target({-2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_x_minus_1_and_facing_S_given_BFL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BFL");

    const Pose target({-1, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_x_minus_1_and_facing_N_given_BFR_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BFR");

    const Pose target({-1, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_y_plus_1_given_BBM_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("BBM");   // B 两次取消倒车状态，恢复前进

    const Pose target({0, 1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_y_plus_1_given_FFM_and_facing_is_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    executor->Execute("FFM");   // F 两次取消加速状态

    const Pose target({0, 1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_keep_pose_given_B_only)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({2, 3, 'W'}));

    executor->Execute("B");

    const Pose target({2, 3, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_keep_pose_given_BB_only)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({2, 3, 'W'}));

    executor->Execute("BB");

    const Pose target({2, 3, 'W'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_keep_reverse_across_execute_calls)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("B");
    executor->Execute("M");

    const Pose target({-1, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_combine_reverse_and_fast_across_execute_calls)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("B");
    executor->Execute("F");
    executor->Execute("L");

    const Pose target({-1, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_x_minus_2_given_BMM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BMM");

    const Pose target({-2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_facing_E_given_BLLLL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    executor->Execute("BLLLL");   // 倒车状态下 L 是右转，转四次回到 E

    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

// ---------------- 以下是 Bus 车型的用例 ----------------

TEST(ExecutorBusTest, should_return_x_plus_1_given_M_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("M");

    const Pose target({1, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_move_then_turn_left_given_L_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("L");

    const Pose target({1, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_move_then_turn_right_given_R_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("R");

    const Pose target({1, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_return_x_plus_2_given_FM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("FM");

    const Pose target({2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_return_x_minus_1_given_BM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("BM");

    const Pose target({-1, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_backward_then_turn_right_given_BL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("BL");

    const Pose target({-1, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_backward_then_turn_left_given_BR_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("BR");

    const Pose target({-1, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_backward_2_given_BFM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("BFM");

    const Pose target({-2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_backward_2_then_turn_right_given_BFL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("BFL");

    const Pose target({-2, 0, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorBusTest, should_move_2_then_turn_left_given_FL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::Bus));

    executor->Execute("FL");

    const Pose target({2, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

// ---------------- 以下是 SportsCar 车型的用例 ----------------

TEST(ExecutorSportsCarTest, should_return_x_plus_2_given_M_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("M");

    const Pose target({2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_turn_left_then_move_given_L_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("L");

    const Pose target({0, 1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_turn_right_then_move_given_R_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("R");

    const Pose target({0, -1, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_return_x_plus_4_given_FM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("FM");

    const Pose target({4, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_return_x_minus_2_given_BM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BM");

    const Pose target({-2, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_turn_right_then_backward_given_BL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BL");

    const Pose target({0, 1, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_turn_left_then_backward_given_BR_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BR");

    const Pose target({0, -1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_move_turn_move_given_FL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("FL");

    const Pose target({1, 1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_backward_turn_right_backward_given_BFL_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BFL");

    const Pose target({-1, 1, 'S'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_backward_turn_left_backward_given_BFR_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BFR");

    const Pose target({-1, -1, 'N'});
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorSportsCarTest, should_return_x_minus_4_given_BFM_and_facing_is_E)
{
    std::unique_ptr<Executor> executor(
        Executor::NewExecutor({0, 0, 'E'}, CarType::SportsCar));

    executor->Execute("BFM");

    const Pose target({-4, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}

}  // namespace adas
