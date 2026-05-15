#include <vector>

struct Node {
  int value;
  int left;
  int right;
};

struct seg_tree {
  std::vector<Node> tree;
  std::vector<int> &data;
  int size;
  seg_tree(std::vector<int> &vec) : data(vec) {
    int s = 1;
    while (s < data.size()) {
      s *= 2;
    }
    size = s * 2 - 1;
    tree.resize(size);
  }
  int get_data_value(int index) {
    if (index >= data.size()) {
      return 0; // neutral element
    }
    return data[index];
  }
  void build(int index) {
    if (index >= size / 2) {
      int data_index = index - size / 2;
      tree[index] = {get_data_value(data_index), data_index, data_index};
      return;
    }
    build(index * 2 + 1);
    build(index * 2 + 2);
    Node left_child = tree[index * 2 + 1];
    Node right_child = tree[index * 2 + 2];
    tree[index] = {left_child.value + right_child.value, left_child.left,
                   right_child.right}; // monoid operation
  }
  int find_sum(int left, int right, int index) {
    if (tree[index].left >= left && tree[index].right <= right) {
      return tree[index].value;
    }
    if (tree[index].right < left || tree[index].left > right) {
      return 0; // neutral element
    }
    return find_sum(left, right, index * 2 + 1) +
           find_sum(left, right, index * 2 + 2);
  }
  void insert_value(int position, int value) {
    if (position >= size || position < 0) {
      return;
    }
    int current_index = position + size / 2;
    tree[current_index].value = value;
    while (current_index != 0) {
      current_index = (current_index - 1) / 2;
      tree[current_index].value =
          tree[current_index * 2 + 1].value + tree[current_index * 2 + 2].value;
    }
  }
};
