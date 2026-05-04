#include "JSONParser.h"
#include <iostream>
#include <fstream>
#include <sstream>

// 读取文件内容
std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// 运行测试
void runTests() {
    std::cout << "=== JSON Parser Tests ===\n\n";
    
    // 测试1: 解析字符串
    try {
        JSONParser parser1("\"Hello, World!\"");
        auto result = parser1.parse();
        std::cout << "Test 1 (String): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 1 failed: " << e.what() << "\n";
    }
    
    // 测试2: 解析数字
    try {
        JSONParser parser2("123.456");
        auto result = parser2.parse();
        std::cout << "Test 2 (Number): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 2 failed: " << e.what() << "\n";
    }
    
    // 测试3: 解析布尔值
    try {
        JSONParser parser3("true");
        auto result = parser3.parse();
        std::cout << "Test 3 (Boolean): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 3 failed: " << e.what() << "\n";
    }
    
    // 测试4: 解析null
    try {
        JSONParser parser4("null");
        auto result = parser4.parse();
        std::cout << "Test 4 (Null): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 4 failed: " << e.what() << "\n";
    }
    
    // 测试5: 解析数组
    try {
        JSONParser parser5("[1, 2, 3, \"four\", true, null]");
        auto result = parser5.parse();
        std::cout << "Test 5 (Array): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 5 failed: " << e.what() << "\n";
    }
    
    // 测试6: 解析对象
    try {
        JSONParser parser6("{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}");
        auto result = parser6.parse();
        std::cout << "Test 6 (Object): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 6 failed: " << e.what() << "\n";
    }
    
    // 测试7: 解析复杂嵌套
    try {
        std::string complex = R"({
            "name": "John Doe",
            "age": 30,
            "isStudent": false,
            "address": {
                "street": "123 Main St",
                "city": "Boston",
                "zipCode": 12345
            },
            "phoneNumbers": [
                {
                    "type": "home",
                    "number": "555-1234"
                },
                {
                    "type": "work",
                    "number": "555-5678"
                }
            ],
            "hobbies": ["reading", "swimming", null]
        })";
        
        JSONParser parser7(complex);
        auto result = parser7.parse();
        std::cout << "Test 7 (Complex): " << result.toString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Test 7 failed: " << e.what() << "\n";
    }
    
    // 测试8: 错误处理
    try {
        JSONParser parser8("{\"name\": \"John\", age: 30}"); // 缺少引号
        auto result = parser8.parse();
        std::cout << "Test 8 (Error handling): This should not print\n";
    } catch (const std::exception& e) {
        std::cout << "Test 8 (Error handling): Caught expected error: " << e.what() << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        // 从文件解析
        try {
            std::string content = readFile(argv[1]);
            JSONParser parser(content);
            auto result = parser.parse();
            std::cout << "Successfully parsed JSON:\n";
            std::cout << result.toString() << "\n";
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    } else {
        // 运行测试
        runTests();
    }
    
    return 0;
}