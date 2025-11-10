#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <cctype>

// JSON数据类型枚举
enum class JsonType {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

// JSON值的基类
class JsonValue {
public:
    virtual ~JsonValue() = default; // 虚析构函数
    virtual JsonType getType() const = 0; // 纯虚函数，返回JSON值的类型
};

// JSON Null类型
class JsonNull : public JsonValue {
public:
    JsonType getType() const override { return JsonType::Null; } // 返回Null类型
};

// JSON Boolean类型
class JsonBoolean : public JsonValue {
public:
    JsonBoolean(bool value) : value(value) {} // 构造函数，初始化布尔值
    JsonType getType() const override { return JsonType::Boolean; } // 返回Boolean类型
    bool getValue() const { return value; } // 获取布尔值
private:
    bool value; // 存储布尔值
};

// JSON Number类型
class JsonNumber : public JsonValue {
public:
    JsonNumber(double value) : value(value) {} // 构造函数，初始化数字值
    JsonType getType() const override { return JsonType::Number; } // 返回Number类型
    double getValue() const { return value; } // 获取数字值
private:
    double value; // 存储数字值
};

// JSON String类型
class JsonString : public JsonValue {
public:
    JsonString(const std::string& value) : value(value) {} // 构造函数，初始化字符串值
    JsonType getType() const override { return JsonType::String; } // 返回String类型
    const std::string& getValue() const { return value; } // 获取字符串值
private:
    std::string value; // 存储字符串值
};

// JSON Array类型
class JsonArray : public JsonValue {
public:
    JsonType getType() const override { return JsonType::Array; } // 返回Array类型
    void addValue(JsonValue* value) { values.push_back(value); } // 添加数组元素
    const std::vector<JsonValue*>& getValues() const { return values; } // 获取数组元素
private:
    std::vector<JsonValue*> values; // 存储数组元素
};

// JSON Object类型
class JsonObject : public JsonValue {
public:
    JsonType getType() const override { return JsonType::Object; } // 返回Object类型
    void addPair(const std::string& key, JsonValue* value) { values[key] = value; } // 添加键值对
    const std::map<std::string, JsonValue*>& getValues() const { return values; } // 获取键值对
private:
    std::map<std::string, JsonValue*> values; // 存储键值对
};

// 跳过空白字符
void skipWhitespace(const std::string& json, size_t& index) {
    while (index < json.size() && std::isspace(json[index])) {
        index++;
    }
}

// 解析字符串
std::string parseString(const std::string& json, size_t& index) {
    std::string result;
    index++; // 跳过开始的引号
    while (index < json.size()) {
        if (json[index] == '"') {
            index++; // 跳过结束的引号
            return result;
        }
        if (json[index] == '\\') {
            index++;
            switch (json[index]) {// 解析转义字符
                case '"': result += '"'; break;
                case '\\': result += '\\'; break;
                case '/': result += '/'; break;
                case 'b': result += '\b'; break;
                case 'f': result += '\f'; break;
                case 'n': result += '\n'; break;
                case 'r': result += '\r'; break;
                case 't': result += '\t'; break;
                default: throw std::runtime_error("Invalid escape sequence");
            }
        } else {
            result += json[index];
        }
        index++;
    }
    throw std::runtime_error("Unterminated string");
}

// 解析数字
double parseNumber(const std::string& json, size_t& index) {
    size_t endIndex = index;// 记录数字结束位置
    while (endIndex < json.size() && (std::isdigit(json[endIndex]) || json[endIndex] == '.' || json[endIndex] == 'e' || json[endIndex] == 'E' || json[endIndex] == '+' || json[endIndex] == '-')) {
        endIndex++; // 找到数字结束位置
    }
    std::string numberStr = json.substr(index, endIndex - index);
    index = endIndex; // 更新索引位置
    return std::stod(numberStr);
}

// 解析JSON值的前向声明
JsonValue* parseValue(const std::string& json, size_t& index);

// 解析数组
JsonArray* parseArray(const std::string& json, size_t& index) {
    JsonArray* array = new JsonArray();
    index++; // 跳过开始的方括号
    skipWhitespace(json, index);
    if (json[index] == ']') {
        index++; // 跳过结束的方括号
        return array;
    }
    while (index < json.size()) {
        skipWhitespace(json, index);
        JsonValue* value = parseValue(json, index);
        array->addValue(value);
        skipWhitespace(json, index);
        if (json[index] == ']') {
            index++; // 跳过结束的方括号
            return array;
        }
        if (json[index] != ',') {
            throw std::runtime_error("Expected ',' or ']'");
        }
        index++; // 跳过逗号
    }
    throw std::runtime_error("Unterminated array");
}

// 解析对象
JsonObject* parseObject(const std::string& json, size_t& index) {
    JsonObject* object = new JsonObject();
    index++; // 跳过开始的括号
    skipWhitespace(json, index);
    if (json[index] == '}') {
        index++; // 跳过结束的括号
        return object;
    }
    while (index < json.size()) {
        skipWhitespace(json, index);
        if (json[index] != '"') {
            throw std::runtime_error("Expected string key");
        }
        std::string key = parseString(json, index);
        skipWhitespace(json, index);
        if (json[index] != ':') {
            throw std::runtime_error("Expected ':'");
        }
        index++; // 跳过冒号
        skipWhitespace(json, index);// 跳过空白字符
        JsonValue* value = parseValue(json, index);// 解析值
        object->addPair(key, value);    // 添加键值对
        skipWhitespace(json, index);
        if (json[index] == '}') {
            index++; // 跳过结束的括号
            return object;
        }
        if (json[index] != ',') {
            throw std::runtime_error("Expected ',' or '}'");
        }
        index++; // 跳过逗号
    }
    throw std::runtime_error("Unterminated object");
}

// 解析JSON值
JsonValue* parseValue(const std::string& json, size_t& index) {
    skipWhitespace(json, index);// 跳过空白字符
    if (json[index] == '"') {// 解析字符串
        return new JsonString(parseString(json, index));
    } else if (json[index] == 't' && json.substr(index, 4) == "true") {
        index += 4;// 解析true
        return new JsonBoolean(true);
    } else if (json[index] == 'f' && json.substr(index, 5) == "false") {
        index += 5;// 解析false
        return new JsonBoolean(false);
    } else if (json[index] == 'n' && json.substr(index, 4) == "null") {
        index += 4;
        return new JsonNull();//解析null
    } else if (json[index] == '-' || std::isdigit(json[index])) {
        return new JsonNumber(parseNumber(json, index));// 解析数字
    } else if (json[index] == '[') {
        return parseArray(json, index);// 解析数组
    } else if (json[index] == '{') {
        return parseObject(json, index);// 解析对象
    } else {
        throw std::runtime_error("Unexpected character");// 抛出异常
    }
}

// 验证JSON字符串格式是否正确
bool isValidJson(const std::string& json) {
    try {
        size_t index = 0;
        parseValue(json, index);
        skipWhitespace(json, index);
        if (index != json.size()) {
            throw std::runtime_error("Unexpected trailing characters");
        }
        return true;
    } catch (const std::exception& e) {
        std::cerr << "JSON parsing error: " << e.what() << std::endl;
        return false;
    }
}

int main() 
{
    std::string json;
    std::cout << "Enter JSON string: ";
    std::getline(std::cin, json); // 从用户输入读取JSON字符串
   // std::string json = R"({"name": "John", "age": 30, "isStudent": false, "courses": ["Math", "Science"], "address": {"city": "New York", "zip": "10001"}})";
    if (isValidJson(json)) { // 验证JSON字符串格式是否正确
        std::cout << "JSON is valid." << std::endl;
    } else {
        std::cout << "JSON is invalid." << std::endl;
    }
    return 0;
}