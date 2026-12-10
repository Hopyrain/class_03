#include "MarkerManager.hpp"

#include <cstddef>
#include <iostream>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

// 基础题 1：统计优先级不低于 threshold 的记录数。
int countPriorityAtLeast(const std::vector<Marker>& markers, int threshold) {
    int count = 0;
    for (const Marker& marker : markers) {
        if (marker.priority >= threshold) {
            ++count;
        }
    }
    return count;
}

// 统一格式打印一条记录。
void printMarker(const Marker& marker) {
    std::cout << "编号 " << marker.id
              << "：位置 (" << marker.x_mm << ", " << marker.y_mm << ")"
              << "，优先级 " << marker.priority << '\n';
}

// Windows 控制台默认使用本地代码页，这里切换成 UTF-8，避免中文乱码。
void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

}  // namespace

int main() {
    enableUtf8Console();

    // ---------------------------------------------------------------
    // 基础题 1：标记记录
    // ---------------------------------------------------------------
    std::cout << "===== 基础题 1：标记记录 =====\n";

    std::vector<Marker> markers = {
        Marker{1, 100.0, 200.0, 80},
        Marker{2, 200.0, -50.0, 95},
        Marker{3, 0.0, 0.0, 60},
    };

    for (const Marker& marker : markers) {
        printMarker(marker);
    }

    std::cout << "优先级不低于 80 的记录数（自由函数统计）："
              << countPriorityAtLeast(markers, 80) << "（预期 2）\n";

    // 指针用 & 取地址、-> 访问成员；引用用 . 访问成员。
    const Marker* firstPtr = &markers.front();
    const Marker& firstRef = markers.front();
    std::cout << "通过指针读取第一条编号：" << firstPtr->id << "（预期 1）\n";
    std::cout << "通过引用读取第一条编号：" << firstRef.id << "（预期 1）\n";

    // ---------------------------------------------------------------
    // 基础题 2：添加与查重
    // ---------------------------------------------------------------
    std::cout << "\n===== 基础题 2：添加与查重 =====\n";

    MarkerManager manager;
    for (const Marker& marker : markers) {
        std::cout << "添加编号 " << marker.id << "："
                  << (manager.add(marker) ? "成功" : "失败") << '\n';
    }

    // 重复编号：应失败。
    const Marker duplicate{2, 10.0, 10.0, 70};
    std::cout << "添加重复编号 2："
              << (manager.add(duplicate) ? "成功（不符合预期）" : "失败（符合预期）") << '\n';

    // 无效优先级：应失败。
    const Marker invalidPriority{4, 50.0, 50.0, 101};
    std::cout << "添加优先级 101："
              << (manager.add(invalidPriority) ? "成功（不符合预期）" : "失败（符合预期）") << '\n';

    std::cout << "编号 2 是否存在（contains）：" << (manager.contains(2) ? "存在" : "不存在") << '\n';
    std::cout << "管理器当前记录数：" << manager.size() << "（预期 3）\n";

    // ---------------------------------------------------------------
    // 基础题 3：展示与统计
    // ---------------------------------------------------------------
    std::cout << "\n===== 基础题 3：展示与统计 =====\n";

    manager.printAll();
    std::cout << "阈值 80 的统计结果：" << manager.countByThreshold(80) << "（预期 2）\n";
    std::cout << "阈值 90 的统计结果：" << manager.countByThreshold(90) << "（预期 1）\n";

    // 空管理器：展示和统计都不应崩溃。
    std::cout << "\n空管理器的展示与统计：\n";
    const MarkerManager emptyManager;
    emptyManager.printAll();
    std::cout << "空管理器阈值 80 的统计结果：" << emptyManager.countByThreshold(80)
              << "（预期 0）\n";

    // ---------------------------------------------------------------
    // 补充边界检查：编号与优先级的取值范围
    // ---------------------------------------------------------------
    std::cout << "\n===== 补充边界检查 =====\n";

    MarkerManager boundary;
    const Marker priorityZero{4, 1.0, 1.0, 0};
    const Marker priorityHundred{5, 2.0, 2.0, 100};
    const Marker idZero{0, 3.0, 3.0, 50};
    const Marker idNegative{-1, 4.0, 4.0, 50};
    const Marker priorityNegative{6, 5.0, 5.0, -1};

    std::cout << "优先级 0 添加："
              << (boundary.add(priorityZero) ? "成功" : "失败") << "（预期成功）\n";
    std::cout << "优先级 100 添加："
              << (boundary.add(priorityHundred) ? "成功" : "失败") << "（预期成功）\n";
    std::cout << "编号 0 添加："
              << (boundary.add(idZero) ? "成功（不符合预期）" : "失败（符合预期）") << '\n';
    std::cout << "编号 -1 添加："
              << (boundary.add(idNegative) ? "成功（不符合预期）" : "失败（符合预期）") << '\n';
    std::cout << "优先级 -1 添加："
              << (boundary.add(priorityNegative) ? "成功（不符合预期）" : "失败（符合预期）") << '\n';
    std::cout << "边界管理器记录数：" << boundary.size() << "（预期 2）\n";
    std::cout << "边界管理器阈值 100 的统计结果：" << boundary.countByThreshold(100)
              << "（预期 1）\n";

    std::cout << "\n全部演示完成。\n";
    return 0;
}
