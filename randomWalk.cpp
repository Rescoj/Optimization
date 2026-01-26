#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <fstream>
#define SCHWEFEL_CONSTANT 418.9829
float schwefel (std::vector <float> input);
float firstDeJong (std::vector <float> input);
float rosenbrock (std::vector <float> input);
float rastrigin (std::vector <float> input);
float griewangk (std::vector <float> input);
float sineWaveEnvelopeSinewave (std::vector <float> input);
float stretchedVSinewave (std::vector <float> input);
float ackleysOne (std::vector <float> input);
float ackleysTwo (std::vector <float> input);
float eggHolder (std::vector <float> input);
void printVector (std::vector <float> input) {
    std::cout << "[";
    for (int i = 0; i < input.size(); i++) {
        std::cout << input[i] << ", ";
    }
    std::cout << "]" << std::endl;
}
std::vector<std::vector<float>> getVectors (int quantity,int dimension) {
    std::ifstream file("nums.txt");
    if (!file) {
        std::cerr << "Error opening file" << std::endl;
        std::exit(1);
    }
    std::vector<std::vector<float>> input(quantity,std::vector<float>(dimension));
    for (int i = 0; i < quantity; ++i) {
        for (int j = 0; j < dimension; ++j) {
            if (!(file >> input[i][j])) {
                std::cerr << "Not enough numbers in nums.txt\n";
                std::exit(1);
            }
        }
    }
}
int main(int argc, char ** argv){
    auto start = std::chrono::system_clock::now();

    int quantity = std::atoi(argv[1]);
    int dimesino = std::atoi(argv[2]);

    std::vector<std::vector<float>> h_Domain = getVectors(quantity,dimesino);
    double output = 0;
    int optimalVector = 0;
    double optimal = 0;

    std::vector<float>input;

    //compute schwefel
    optimal = 512;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = schwefel(input);
        output = (SCHWEFEL_CONSTANT * input.size())- output;
        if (std::abs(output) < optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    //compute 1st de jongs
    optimal = 100;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = firstDeJong(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    //compute rosenbrock
    optimal = 100;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = rosenbrock(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    optimal = 30;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = rastrigin(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    optimal = 500;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = griewangk(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    optimal = 30;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = sineWaveEnvelopeSinewave(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    optimal = 30;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = stretchedVSinewave(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;
    optimal = 32;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = ackleysOne(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;
    optimal = 32;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = ackleysTwo(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
        output = 0;
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    optimal = 500;
    for (int i = 0; i < quantity; i++) {
        input = h_Domain[i];
        output = eggHolder(input);
        if (std::abs(output)<optimal) {
            optimal = output;
            optimalVector = i;
        }
    }
    printVector(h_Domain[optimalVector]);
    std::cout << "= " << optimal << std::endl;

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed Time = " << elapsed.count() << std::endl;
}

//slight deviation for schwefel
float schwefel (std::vector<float> input){
    float result = 0.0;

    //compute summation
    for (int i = 0; i < input.size(); i++)
    {
        result = (-input[i] * std::sin(std::sqrt(std::abs(input[i])))) + result;
    }
    result = result * (-1);
    result = (SCHWEFEL_CONSTANT * input.size()) + result;
    return result;
}
float firstDeJong (std::vector <float> input)
{
    float result = 0.0;

    //compute summation
    for (int i = 0; i < input.size(); i++)
    {
        result = result + (input[i] * input[i]);
    }
    return result;
}

//slight deviation
float rosenbrock (std::vector <float> input)
{
    float result = 0.0;
    for (int i = 0; i < input.size() - 1; i++)
    {
        result = result + ((100 * std::pow(input[i] * input[i] - input[i + 1],2) + std::pow(1 - input[i],2)));
    }
    return result;
}

float rastrigin (std::vector <float> input)
{
    float result = 0.0;

    //compute the summation
    for (int i = 0; i < input.size(); i++)
    {
        result = result + ((std::pow(input[i],2) - 10 * std::cos(2 * M_PI * input[i])));
    }


    result = result + 10 * input.size();
    return result;
}

float griewangk (std::vector <float> input)
{
    float result_sum = 0.0;
    float result_product = 0.0;

    //compute sum
    for (int i = 0; i < input.size(); i++)
    {
        result_sum = result_sum + (std::pow(input[i],2)/4000);
    }
    //compute product
    for (int i = 0; i < input.size(); i++)
    {

        //divide by zero issue in the square root function
        result_product = result_product * (std::cos(input[i]/std::sqrt(i + 1)));
    }
    std::cout << result_product << std::endl;
    return 1 + result_sum - result_product;
}

float sineEnvelopeSineWave (std::vector <float> input)
{
    float result = 0.0;
    float tempResult = 0.0;
    float tempResult2 = 0.0;

    for (int i = 0; i < input.size() - 1; i++)
    {
        tempResult = std::pow(input[i],2) + std::pow(input[i+1],2) - 0.5;
        tempResult = std::sin(tempResult);
        tempResult = std::pow(tempResult,2);

        tempResult2 = std::pow(input[i],2) + std::pow(input[i+1],2);
        tempResult2 = tempResult2 * 0.001 + 1;
        tempResult2 = std::pow(tempResult2,2);
        tempResult = tempResult/tempResult2;
        tempResult = tempResult + 0.5;
        result = result + tempResult;

    }
    return -result;
}
float stretchedVSineWave(std::vector <float> input) {
    float result = 0.0;
    float tempResult = 0.0;
    float tempResult2 = 0.0;
    for (int i = 0; i < input.size() - 1; i++) {
        tempResult = std::pow(input[i],2) + std::pow(input[i+1],2);
        tempResult = std::pow(tempResult,.25);

        tempResult2 = std::pow(input[i],2) + std::pow(input[i+1],2);
        tempResult2 = std::pow(tempResult2,.1) * 50;
        tempResult2 = std::pow(tempResult2,2);
        tempResult2 = std::sin(tempResult2);
        tempResult = tempResult * tempResult2 + 1;
        result = result + tempResult;
    }
    return result;
}
float ackleysOne(std::vector <float> input) {
    float result = 0.0;
    float tempResult = 0.0;
    float tempResult2 = 0.0;

    for (int i = 0; i < input.size() - 1; i++) {
        tempResult = std::pow(input[i],2) + std::pow(input[i+1],2);
        tempResult = std::sqrt(tempResult);
        tempResult = tempResult / (std::pow(std::numbers::e,.2));

        tempResult2 = std::cos(2 * input[i]) * 3;
        tempResult2 = tempResult2 + std::sin(2*input[i+1]);
        result = result + (tempResult + tempResult2);
    }
    return result;
}
float ackleysTwo(std::vector <float> input) {
    float result = 0.0;
    float tempResult = 0.0;
    float tempResult2 = 0.0;

    for (int i = 0; i < input.size() - 1; i++) {
        tempResult = std::pow(input[i],2) + std::pow(input[i+1],2);
        tempResult = tempResult/2;
        tempResult = std::sqrt(tempResult) * 0.2;
        tempResult = std::pow(std::numbers::e,tempResult);
        tempResult = 20 / tempResult;

        tempResult2 = std::cos(2 * M_1_PI * input[i]);
        tempResult2 = tempResult2 + std::cos(2 * M_1_PI * input[i]) * 0.5;
        tempResult2 = std::pow(std::numbers::e, tempResult2);
        result = result + (20 + std::numbers::e - tempResult - tempResult2);
    }
    return result;
}
float eggHolder (std::vector <float> input) {
    float result = 0.0;
    float tempResult = 0.0;
    float tempResult2 = 0.0;

    for (int i = 0; i < input.size() - 1; i++) {
        tempResult = input[i] - input[i + 1] - 47;
        tempResult = std::abs(tempResult);
        tempResult = std::sqrt(tempResult);
        tempResult = std::sin(tempResult) * input[i];
        tempResult = tempResult * (-1);

        tempResult2 = input[i+1] + 47 + (input[i]/2);
        tempResult2 = std::abs(tempResult2);
        tempResult2 = std::sqrt(tempResult2);
        tempResult2 = std::sqrt(tempResult2);
        tempResult2 = tempResult2 * (input[i+1] + 47);
        tempResult2 = tempResult2 * (-1);
        result = result + (tempResult + tempResult2);
    }
    return result;
}
