#include <iostream>
#include <vector>
#include <string>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    std::string operation;
    std::vector<double> operands;
    
    po::options_description desc("Мультипликативный калькулятор\n\nДопустимые опции");
    desc.add_options()
        ("help,h", "Показать справку по использованию")
        ("operation,o", po::value<std::string>(&operation)->required(), 
         "Операция: multiply (умножение) или divide (деление)")
        ("operands", po::value<std::vector<double>>(&operands)->multitoken()->required(), 
         "Операнды (2-4 числа)")
    ;
    
    po::positional_options_description p;
    p.add("operands", -1);
    
    po::variables_map vm;
    
    try {
        po::store(po::command_line_parser(argc, argv)
            .options(desc)
            .positional(p)
            .run(), 
            vm);
            
        if (vm.count("help")) {
            std::cout << desc << std::endl;
            std::cout << "\nПримеры использования:\n";
            std::cout << "  calculator -o multiply 2 3 4\n";
            std::cout << "  calculator --operation divide 10 2 5\n";
            std::cout << "  calculator -o multiply 5 6\n";
            return 0;
        }
        
        po::notify(vm);
        
    } catch (po::error& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        std::cerr << desc << std::endl;
        return 1;
    }
    
    if (operation != "multiply" && operation != "divide") {
        std::cerr << "Ошибка: неизвестная операция '" << operation << "'" << std::endl;
        std::cerr << "Допустимые операции: multiply, divide" << std::endl;
        return 1;
    }
    
    if (operands.size() < 2 || operands.size() > 4) {
        std::cerr << "Ошибка: количество операндов должно быть от 2 до 4" << std::endl;
        return 1;
    }
    
    try {
        double result = operands[0];
        
        if (operation == "multiply") {
            for (size_t i = 1; i < operands.size(); ++i) {
                result *= operands[i];
            }
            std::cout << "Результат умножения: ";
            for (size_t i = 0; i < operands.size(); ++i) {
                std::cout << operands[i];
                if (i < operands.size() - 1) std::cout << " * ";
            }
            std::cout << " = " << result << std::endl;
            
        } else if (operation == "divide") {
            for (size_t i = 1; i < operands.size(); ++i) {
                if (operands[i] == 0) {
                    std::cerr << "Ошибка: деление на ноль!" << std::endl;
                    return 1;
                }
                result /= operands[i];
            }
            std::cout << "Результат деления: ";
            for (size_t i = 0; i < operands.size(); ++i) {
                std::cout << operands[i];
                if (i < operands.size() - 1) std::cout << " / ";
            }
            std::cout << " = " << result << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при вычислении: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
