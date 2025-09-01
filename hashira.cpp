#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "json.hpp" 

using json = nlohmann::json;

std::vector<long double> multiply_polynomial(const std::vector<long double>& coefficients, long double root) {
    std::vector<long double> new_coefficients(coefficients.size() + 1, 0.0);
    
    for (size_t i = 0; i < coefficients.size(); ++i) {
        new_coefficients[i] += coefficients[i]; 
        new_coefficients[i+1] -= coefficients[i] * root; 
    }
    return new_coefficients;
}

int main() {
    std::string json_data = R"({
        "keys": {
            "n": 10,
            "k": 7
        },
        "1": {
            "base": "6",
            "value": "13444211440455345511"
        },
        "2": {
            "base": "15",
            "value": "aed7015a346d635"
        },
        "3": {
            "base": "15",
            "value": "6aeeb69631c227c"
        },
        "4": {
            "base": "16",
            "value": "e1b5e05623d881f"
        },
        "5": {
            "base": "8",
            "value": "316034514573652620673"
        },
        "6": {
            "base": "3",
            "value": "2122212201122002221120200210011020220200"
        },
        "7": {
            "base": "3",
            "value": "20120221122211000100210021102001201112121"
        },
        "8": {
            "base": "6",
            "value": "20220554335330240002224253"
        },
        "9": {
            "base": "12",
            "value": "45153788322a1255483"
        },
        "10": {
            "base": "7",
            "value": "1101613130313526312514143"
        }
    })";

    try {
        json data = json::parse(json_data);
        int k = data["keys"]["k"];
        int degree = k - 1;

        std::vector<long double> decoded_roots;
        for (int i = 1; i <= degree; ++i) {
            std::string key = std::to_string(i);
            std::string value_str = data[key]["value"];
            int base = std::stoi(data[key]["base"].get<std::string>());
            
            long double root = static_cast<long double>(std::stoull(value_str, nullptr, base));
            decoded_roots.push_back(root);
        }

        std::vector<long double> coefficients = {1.0};
        
        for (long double root : decoded_roots) {
            coefficients = multiply_polynomial(coefficients, root);
        }
        
        std::cout.precision(20);
        std::cout << std::fixed;

        std::cout << "The decoded roots are: ";
        for (long double root : decoded_roots) {
            std::cout << root << " ";
        }
        std::cout << std::endl;

        std::cout << "The degree of the polynomial is: " << degree << std::endl;
        std::cout << "The coefficients of the polynomial, assuming a = 1, are:" << std::endl;
        std::cout << "Coefficient 'a' (leading coefficient): " << coefficients[0] << std::endl;
        std::cout << "Coefficient 'b': " << coefficients[1] << std::endl;
        std::cout << "Coefficient 'c': " << coefficients[2] << std::endl;
        std::cout << "Coefficient 'd': " << coefficients[3] << std::endl;
        std::cout << "Coefficient 'e': " << coefficients[4] << std::endl;
        std::cout << "Coefficient 'f': " << coefficients[5] << std::endl;
        std::cout << "Coefficient 'g': " << coefficients[6] << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
