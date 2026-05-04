#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <optional>
#include <cctype>
#include <stdexcept>

class JSONParser {
public:
    // JSON值类型定义
    enum class Type {
        Null,
        Boolean,
        Number,
        String,
        Array,
        Object
    };

    // JSON值类
    class Value {
    private:
        Type type;
        std::variant<std::nullptr_t, bool, double, std::string, 
                     std::vector<Value>, std::map<std::string, Value>> data;

    public:
        // 构造函数
        Value() : type(Type::Null), data(nullptr) {}
        Value(Type t) : type(t) {
            switch(t) {
                case Type::Null: data = nullptr; break;
                case Type::Boolean: data = false; break;
                case Type::Number: data = 0.0; break;
                case Type::String: data = std::string(); break;
                case Type::Array: data = std::vector<Value>(); break;
                case Type::Object: data = std::map<std::string, Value>(); break;
            }
        }
        
        // 类型判断
        Type getType() const { return type; }
        bool isNull() const { return type == Type::Null; }
        bool isBool() const { return type == Type::Boolean; }
        bool isNumber() const { return type == Type::Number; }
        bool isString() const { return type == Type::String; }
        bool isArray() const { return type == Type::Array; }
        bool isObject() const { return type == Type::Object; }

        // 获取值
        bool asBool() const { 
            if (type != Type::Boolean) throw std::runtime_error("Not a boolean");
            return std::get<bool>(data);
        }
        
        double asNumber() const { 
            if (type != Type::Number) throw std::runtime_error("Not a number");
            return std::get<double>(data);
        }
        
        const std::string& asString() const { 
            if (type != Type::String) throw std::runtime_error("Not a string");
            return std::get<std::string>(data);
        }
        
        const std::vector<Value>& asArray() const { 
            if (type != Type::Array) throw std::runtime_error("Not an array");
            return std::get<std::vector<Value>>(data);
        }
        
        const std::map<std::string, Value>& asObject() const { 
            if (type != Type::Object) throw std::runtime_error("Not an object");
            return std::get<std::map<std::string, Value>>(data);
        }

        std::vector<Value>& asArray() { 
            if (type != Type::Array) throw std::runtime_error("Not an array");
            return std::get<std::vector<Value>>(data);
        }
        
        std::map<std::string, Value>& asObject() { 
            if (type != Type::Object) throw std::runtime_error("Not an object");
            return std::get<std::map<std::string, Value>>(data);
        }

        // 设置值
        void setNull() { type = Type::Null; data = nullptr; }
        void setBool(bool b) { type = Type::Boolean; data = b; }
        void setNumber(double n) { type = Type::Number; data = n; }
        void setString(const std::string& s) { type = Type::String; data = s; }
        
        void setArray() { type = Type::Array; data = std::vector<Value>(); }
        void setObject() { type = Type::Object; data = std::map<std::string, Value>(); }

        // 数组和对象操作
        void arrayPushBack(const Value& v) {
            if (type != Type::Array) throw std::runtime_error("Not an array");
            std::get<std::vector<Value>>(data).push_back(v);
        }

        void objectInsert(const std::string& key, const Value& v) {
            if (type != Type::Object) throw std::runtime_error("Not an object");
            std::get<std::map<std::string, Value>>(data)[key] = v;
        }

        // 美化输出
        std::string toString(int indent = 0) const {
        std::string result;
        std::string indentStr(indent, ' ');
    
        switch (type) {
        case Type::Null:
            result = "null";
            break;
            
        case Type::Boolean:
            result = asBool() ? "true" : "false";
            break;
            
        case Type::Number: {
            double num = asNumber();
            
            // 判断一个浮点数是否是整数。
            if (num == static_cast<long long>(num)) {
                result = std::to_string(static_cast<long long>(num));
            } else {
                // 使用科学计数法表示大数
                char buffer[64];
                snprintf(buffer, sizeof(buffer), "%g", num);
                result = buffer;
            }
            break;
        }
            
        case Type::String: {
            std::string s = asString();
            result = "\"";
            
            // 转义特殊字符
            for (char c : s) {
                switch (c) {
                    case '"': result += "\\\""; break;
                    case '\\': result += "\\\\"; break;
                    case '\b': result += "\\b"; break;
                    case '\f': result += "\\f"; break;
                    case '\n': result += "\\n"; break;
                    case '\r': result += "\\r"; break;
                    case '\t': result += "\\t"; break;
                    default:
                        if (c >= 0 && c < 0x20) {
                            // 控制字符转为Unicode转义
                            char buf[7];
                            snprintf(buf, sizeof(buf), "\\u%04x", c);
                            result += buf;
                        } else {
                            result += c;
                        }
                }
            }
            
            result += "\"";
            break;
        }
            
        case Type::Array:
            result = "[\n";
            for (size_t i = 0; i < asArray().size(); ++i) {
                result += indentStr + "  " + asArray()[i].toString(indent + 2);
                if (i < asArray().size() - 1) result += ",";
                result += "\n";
            }
            result += indentStr + "]";
            break;
            
        case Type::Object:
            result = "{\n";
            size_t i = 0;
            for (const auto& [key, value] : asObject()) {
                result += indentStr + "  \"" + key + "\": " + value.toString(indent + 2);
                if (i < asObject().size() - 1) result += ",";
                result += "\n";
                ++i;
            }
            result += indentStr + "}";
            break;
    }
    
    return result;
    }
};

private:
    std::string input;
    size_t position;
    int line;
    int column;

    // 跳过空白字符
    void skipWhitespace() {
    while (position < input.length()) {
        char c = input[position];
        if (c == ' ' || c == '\t') {
            column++;
            position++;
        }
        else if (c == '\n') {
            line++;
            column = 1;
            position++;
        }
        else if (c == '\r') {       
            line++;
            column = 1;
            position++;
            if (position < input.length() && input[position] == '\n') {
                position++;
            }
        }
        else {
            break;
        }
      }
    }

    // 获取当前位置字符
    char current() const {
        if (position >= input.length()) return '\0';
        return input[position];
    }

    // 消费一个字符
    char consume() {
        if (position >= input.length()) return '\0';
        char c = input[position++];
        column++;
        return c;
    }

    // 检查是否匹配预期字符
    bool match(char expected) {
        skipWhitespace();
        if (current() != expected) return false;
        consume();
        return true;
    }

    // 抛出错位异常
    void error(const std::string& message) {
        throw std::runtime_error("Parse error at line " + std::to_string(line) + 
                                ", column " + std::to_string(column) + ": " + message);
    }

    // 解析入口
    Value parseValue() {
        skipWhitespace();
        
        char c = current();
        switch (c) {
            case 'n': return parseNull();
            case 't': case 'f': return parseBoolean();
            case '"': return parseString();
            case '[': return parseArray();
            case '{': return parseObject();
            case '-': case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
            return parseNumber();
            default:
                error("Unexpected character: " + std::string(1, c));
                return Value();
        }
    }

    // 解析null
    Value parseNull() {
        if (input.substr(position, 4) == "null") {
            position += 4;
            column += 4;
            return Value(Type::Null);
        }
        error("Expected 'null'");
        return Value();
    }

    // 解析布尔值
    Value parseBoolean() {
        if (input.substr(position, 4) == "true") {
            position += 4;
            column += 4;
            Value v(Type::Boolean);
            v.setBool(true);
            return v;
        } else if (input.substr(position, 5) == "false") {
            position += 5;
            column += 5;
            Value v(Type::Boolean);
            v.setBool(false);
            return v;
        }
        error("Expected 'true' or 'false'");
        return Value();
    }

    // 解析字符串
    Value parseString() {
        consume(); // 跳过开头的引号
        std::string result;
        
        while (position < input.length()) {
            char c = consume();
            
            //检测字符串结束并返回解析结果。
            if (c == '"') {
                Value v(Type::String);
                v.setString(result);
                return v;
            }
            
            if (c == '\\') {
                // 处理转义字符
                if (position >= input.length()) error("Unterminated escape sequence");
                
                char escaped = consume();
                switch (escaped) {
                    case '"': result += '"'; break;
                    case '\\': result += '\\'; break;
                    case '/': result += '/'; break;
                    case 'b': result += '\b'; break;
                    case 'f': result += '\f'; break;
                    case 'n': result += '\n'; break;
                    case 'r': result += '\r'; break;
                    case 't': result += '\t'; break;
                    default: error("Invalid escape sequence: \\" + std::string(1, escaped));
                }
            } else {
                result += c;
            }
        }
        
        error("Unterminated string");
        return Value();
    }

    // 解析数字
    Value parseNumber() {
    size_t start = position;
    
    // 处理负号
    if (current() == '-') consume();
    
    // 整数部分
    if (current() == '0') {
        consume();
    } else if (isdigit(current())) {
        while (isdigit(current())) consume();
    } else {
        error("Invalid number format");
    }
    
    // 小数部分
    if (current() == '.') {
        consume();
        if (!isdigit(current())) error("Expected digits after decimal point");
        while (isdigit(current())) consume();
    }
    
    // 指数部分
    if (current() == 'e' || current() == 'E') {
        consume();
        if (current() == '+' || current() == '-') consume();
        if (!isdigit(current())) error("Expected digits after exponent");
        while (isdigit(current())) consume();
    }
    
    std::string numStr = input.substr(start, position - start);
    
    // 使用更高精度的转换
    Value v(Type::Number);
    
    // 检查是否为科学计数法
    if (numStr.find('e') != std::string::npos || numStr.find('E') != std::string::npos) {
        // 使用字符串形式保留科学计数法
        char* end;
        double num = strtod(numStr.c_str(), &end);
        v.setNumber(num);
    } else {
        // 普通数字
        char* end;
        double num = strtod(numStr.c_str(), &end);
        v.setNumber(num);
    }
    return v;
}
    // 解析数组
    Value parseArray() {
        consume(); // 跳过 '['
        skipWhitespace();
        
        Value v(Type::Array);
        
        // 空数组
        if (current() == ']') {
            consume();
            return v;
        }
        
        while (true) {
            // 解析数组元素
            v.arrayPushBack(parseValue());
            skipWhitespace();
            
            // 下一个字符应该是 ',' 或 ']'
            if (current() == ']') {
                consume();
                break;
            } else if (current() == ',') {
                consume();
                skipWhitespace();
            } else {
                error("Expected ',' or ']' in array");
            }
        }
        
        return v;
    }

    // 解析对象
    Value parseObject() {
        consume(); // 跳过 '{'
        skipWhitespace();
        
        Value v(Type::Object);
        
        // 空对象
        if (current() == '}') {
            consume();
            return v;
        }
        
        while (true) {
            // 解析键
            if (current() != '"') error("Expected string key in object");
            Value keyVal = parseString();
            std::string key = keyVal.asString();
            
            skipWhitespace();
            
            // 解析冒号
            if (current() != ':') error("Expected ':' after object key");
            consume();
            
            skipWhitespace();
            
            // 解析值
            Value val = parseValue();
            v.objectInsert(key, val);
            
            skipWhitespace();
            
            // 下一个字符应该是 ',' 或 '}'
            if (current() == '}') {
                consume();
                break;
            } else if (current() == ',') {
                consume();
                skipWhitespace();
            } else {
                error("Expected ',' or '}' in object");
            }
        }
        
        return v;
}

public:
    JSONParser(const std::string& json) : input(json), position(0), line(1), column(1) {}

    Value parse() {
        Value result = parseValue();
        skipWhitespace();
        
        // 检查是否还有多余字符
        if (position < input.length()) {
            error("Unexpected characters after JSON value");
        }
        
        return result;
    }
};

#endif 