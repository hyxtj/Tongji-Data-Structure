from itertools import product

# 定义群的元素
elements = ['e', 'a', 'b', 'd']

# 生成所有可能的乘法表
def generate_multiplication_table():
    table = {}
    for x in elements:
        for y in elements:
            table[(x, y)] = None
    return table

# 验证是否满足群的公理
def is_group(table):
    # 1. 封闭性
    for x in elements:
        for y in elements:
            if table[(x, y)] not in elements:
                return False

    # 2. 单位元
    for x in elements:
        if table[(x, 'e')] != x or table[('e', x)] != x:
            return False

    # 3. 逆元
    for x in elements:
        found_inverse = False
        for y in elements:
            if table[(x, y)] == 'e' and table[(y, x)] == 'e':
                found_inverse = True
                break
        if not found_inverse:
            return False

    # 4. 结合性
    for x in elements:
        for y in elements:
            for z in elements:
                if table[(table[(x, y)], z)] != table[(x, table[(y, z)])]:
                    return False

    return True

# 生成所有可能的乘法表并验证
def generate_and_validate_tables():
    all_tables = []
    possible_values = elements.copy()
    
    # 利用已知的群结构减少搜索空间
    known_groups = [
        {'e': 'e', 'a': 'a', 'b': 'b', 'd': 'd'},  # 克莱因四元群
        #{'e': 'e', 'a': 'a', 'b': 'b', 'd': 'd'},  # 四阶循环群
    ]
    
    for known_group in known_groups:
        table = generate_multiplication_table()
        for x in elements:
            for y in elements:
                table[(x, y)] = known_group[x] if x == y else known_group[y]
        if is_group(table):
            all_tables.append(table)
    for values in product(possible_values, repeat=len(elements)**2):
        table = generate_multiplication_table()
        index = 0
        for x in elements:
            for y in elements:
                table[(x, y)] = values[index]
                index += 1
        if is_group(table):
            all_tables.append(table)
    
    return all_tables

# 打印乘法表
def print_table(table):
    print("   ", end="")
    for x in elements:
        print(f"{x:>3}", end="")
    print()
    for x in elements:
        print(f"{x:>3}", end="")
        for y in elements:
            print(f"{table[(x, y)]:>3}", end="")
        print()
    print()

# 生成并打印所有满足群定义的乘法表
all_tables = generate_and_validate_tables()
for table in all_tables:
    print_table(table)