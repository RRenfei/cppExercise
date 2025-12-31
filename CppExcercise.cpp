#include <iostream>
#include <map>
#include <unordered_map>
#include <string>

/*
 * std::map 学习笔记
 *
 * 基本概念:
 * - std::map 是一个关联容器，存储键值对(key-value pairs)
 * - 内部实现基于红黑树，元素按键自动排序
 * - 键必须唯一，不允许重复
 * - 查找、插入、删除的时间复杂度为 O(log n)
 *
 * 基本语法:
 * 1. 声明: std::map<KeyType, ValueType> mapName;
 * 2. 插入: mapName[key] = value; 或 mapName.insert({key, value});
 * 3. 访问: mapName[key] 或 mapName.at(key)
 * 4. 查找: mapName.find(key) 返回迭代器
 * 5. 删除: mapName.erase(key)
 * 6. 大小: mapName.size()
 * 7. 遍历: 使用迭代器或范围for循环
 *
 * 注意事项:
 * - operator[] 如果键不存在会自动创建，at() 会抛出异常
 * - 元素按键的升序自动排序
 */
void stdMap() {
    std::cout << "=== std::map 演示 ===" << std::endl;

    // 创建一个存储学生姓名和分数的map
    std::map<std::string, int> studentScores;

    // 插入数据 - 方法1: 使用[]运算符
    studentScores["Alice"] = 95;
    studentScores["Bob"] = 87;
    studentScores["Charlie"] = 92;

    // 插入数据 - 方法2: 使用insert
    studentScores.insert({ "David", 88 });
    studentScores.insert(std::make_pair("Eve", 90));

    // 访问元素
    std::cout << "Alice的分数: " << studentScores["Alice"] << std::endl;

    // 使用at()访问(更安全，键不存在时会抛出异常)
    try {
        std::cout << "Bob的分数: " << studentScores.at("Bob") << std::endl;
    }
    catch (const std::out_of_range& e) {
        std::cout << "键不存在!" << std::endl;
    }

    // 查找元素
    auto it = studentScores.find("Charlie");
    if (it != studentScores.end()) {
        std::cout << "找到了 " << it->first << ", 分数: " << it->second << std::endl;
    }

    // 检查键是否存在
    if (studentScores.count("Frank") == 0) {
        std::cout << "Frank不在记录中" << std::endl;
    }

    // 遍历map - 注意元素会按键的字母顺序排序
    std::cout << "\n所有学生分数(按姓名排序):" << std::endl;
    for (const auto& pair : studentScores) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    // 修改值
    studentScores["Alice"] = 98;
    std::cout << "\nAlice更新后的分数: " << studentScores["Alice"] << std::endl;

    // 删除元素
    studentScores.erase("Bob");
    std::cout << "删除Bob后，map大小: " << studentScores.size() << std::endl;

    std::cout << std::endl;
}

/*
 * std::unordered_map 学习笔记
 *
 * 基本概念:
 * - std::unordered_map 是一个关联容器，存储键值对
 * - 内部实现基于哈希表，元素无序存储
 * - 键必须唯一，不允许重复
 * - 查找、插入、删除的平均时间复杂度为 O(1)，最坏情况 O(n)
 *
 * 基本语法:
 * 1. 声明: std::unordered_map<KeyType, ValueType> mapName;
 * 2. 插入: mapName[key] = value; 或 mapName.insert({key, value});
 * 3. 访问: mapName[key] 或 mapName.at(key)
 * 4. 查找: mapName.find(key) 返回迭代器
 * 5. 删除: mapName.erase(key)
 * 6. 大小: mapName.size()
 * 7. 遍历: 使用迭代器或范围for循环
 *
 * 与std::map的区别:
 * - unordered_map 更快(平均O(1) vs O(log n))
 * - unordered_map 元素无序，map有序
 * - unordered_map 需要键类型可哈希
 * - 当需要排序时用map，需要速度时用unordered_map
 */
void stdUnorderedMap() {
    std::cout << "=== std::unordered_map 演示 ===" << std::endl;

    // 创建一个存储单词频率的unordered_map
    std::unordered_map<std::string, int> wordCount;

    // 模拟统计一段文本中的单词频率
    std::string text[] = { "hello", "world", "hello", "cpp", "world", "hello", "map" };

    // 统计词频
    for (const auto& word : text) {
        wordCount[word]++;  // 如果键不存在，会自动初始化为0再加1
    }

    // 输出词频统计 - 注意顺序是无序的
    std::cout << "词频统计(无序):" << std::endl;
    for (const auto& pair : wordCount) {
        std::cout << pair.first << ": " << pair.second << " 次" << std::endl;
    }

    // 查找特定单词
    std::string searchWord = "hello";
    auto it = wordCount.find(searchWord);
    if (it != wordCount.end()) {
        std::cout << "\n'" << searchWord << "' 出现了 " << it->second << " 次" << std::endl;
    }

    // 使用count()检查键是否存在
    if (wordCount.count("python") == 0) {
        std::cout << "'python' 没有出现在文本中" << std::endl;
    }

    // 插入新元素
    wordCount.insert({ "programming", 5 });
    wordCount["language"] = 3;

    // 获取容器大小
    std::cout << "\n字典中共有 " << wordCount.size() << " 个不同的单词" << std::endl;

    // 删除元素
    wordCount.erase("map");
    std::cout << "删除'map'后，字典大小: " << wordCount.size() << std::endl;

    // 清空容器
    // wordCount.clear();

    // 检查是否为空
    if (!wordCount.empty()) {
        std::cout << "字典不为空" << std::endl;
    }

    std::cout << std::endl;
}

int main() {
    // 调用std::map演示
    stdMap();

    // 调用std::unordered_map演示
    stdUnorderedMap();

    return 0;
}