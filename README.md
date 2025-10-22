# 高效的 C++ unordered_map 实现

一个简单但高效的哈希表实现，支持基本的插入、查找、删除操作。

## 功能特性
- 链地址法解决哈希冲突
- 动态扩容
- 负载因子控制
- 标准容器接口风格

## 构建和运行
```bash
mkdir build && cd build
cmake ..
make

# 运行测试
./test_unordered_map

# 运行性能测试
./benchmark

# 运行示例
./example