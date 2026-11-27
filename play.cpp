#include <iostream>
#include <string>

#include "car.h"

int main()
{
    int a, b;
    char c;
    std::cout << "init pose: <x> <y> <N|S|E|W>, e.g. 2 5 N\n";
    std::cin >> a >> b >> c; // 读初始位置，比如 "2 5 N"
    adas::Executor *e = adas::Executor::NewExecutor({a, b, c});
    std::cout << "start: (" << a << ", " << b << ", " << c << ")\n";
    std::string cmd;
    std::cout << "commands: M=move, L=turn left, R=turn right, x=quit\n";
    while (std::cin >> cmd) // 一直到 EOF（Ctrl+Z 回车）
    {

        if (cmd == "x")
            break; // 输入 x 退出

        e->Execute(cmd);

        const adas::Pose p = e->Query();
        std::cout << "(" << p.x << ", " << p.y << ", " << p.heading << ")\n";
    }

    delete e;
    return 0;
}