#include <iostream>
#include <vector>
#include <optional>
#include <cassert>


std::optional<int> safeAccess(const std::vector<int>& data, int index) {
	if (index < 0 || static_cast<std::size_t>(index) >= data.size()) {
		return std::nullopt;
	}
    
	return data[static_cast<std::size_t>(index)];
}



// テスト用メイン関数
int main() {
    const std::vector<int> data = {10, 20, 30};
    const std::vector<int> empty = {};

    // 正常系
    assert(safeAccess(data, 0) == 10);
    assert(safeAccess(data, 1) == 20);
    assert(safeAccess(data, 2) == 30);

    // 範囲外アクセス
    assert(safeAccess(data, 3) == std::nullopt);
    assert(safeAccess(data, 100) == std::nullopt);

    // 負のインデックス
    assert(safeAccess(data, -1) == std::nullopt);

    // 空の配列
    assert(safeAccess(empty, 0) == std::nullopt);

    // 要素の値が0の場合
    assert(safeAccess({0}, 0) == 0);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}