#pragma once

#include <cstddef>
#include <vector>

// 机器人标记：编号、坐标（单位：毫米）、优先级。
struct Marker {
    int id = 0;
    double x_mm = 0.0;
    double y_mm = 0.0;
    int priority = 0;
};

// 标记管理器：负责添加、查重、展示和按阈值统计。
// 所有数据都保存在私有的 vector 里，main.cpp 只能通过公开成员函数操作。
class MarkerManager {
public:
    // 添加一条记录：成功返回 true。
    // 编号必须大于 0、优先级必须在 0～100、编号不能重复，否则返回 false 且不修改已有数据。
    bool add(const Marker& marker);

    // 检查编号是否存在，不修改任何数据。
    bool contains(int id) const;

    // 展示全部记录，不修改任何数据。
    void printAll() const;

    // 统计优先级不低于 threshold 的记录数，不修改任何数据。
    std::size_t countByThreshold(int threshold) const;

    // 当前记录条数。
    std::size_t size() const;

private:
    std::vector<Marker> markers_;
};
