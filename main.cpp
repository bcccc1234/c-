#include "car.h"
#include <cstdio>
int main()
{
    adas::Executor *e = adas::Executor::NewExecutor({2, 5, 'N'});
    e->Execute("MMMMMLMMMMMRMMMMMLLLMMRRMMLMMMMMMRRMMMMMMMMMMMMM");
    adas::Pose a = e->Query();
    printf("(%d,%d,%c)\n", a.x, a.y, a.heading);
    delete e;
}