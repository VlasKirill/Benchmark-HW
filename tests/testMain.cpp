#include <iostream>
#include <functional>
#include <random>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <filesystem>

#include "Timer.h"
#include "Sorting.h"

template<typename T>
std::string ToString(const T& value)
{
    std::stringstream ss;
    ss << value;
    return ss.str();
}

std::string GetTestResultsPath(const std::string& filename)
{
    std::filesystem::path exePath = std::filesystem::current_path();

    std::filesystem::path projectRoot = exePath;

    while (!projectRoot.empty())
    {
        if (std::filesystem::exists(projectRoot / "src") &&
            std::filesystem::exists(projectRoot / "tests"))
        {
            break;
        }
        projectRoot = projectRoot.parent_path();
        if (projectRoot == projectRoot.parent_path())
        {
            projectRoot = exePath;
            break;
        }
    }

    std::filesystem::path resultsDir = projectRoot / "TestResults";

    if (!std::filesystem::exists(resultsDir))
    {
        std::filesystem::create_directory(resultsDir);
        std::cout << "Created directory: " << resultsDir.string() << std::endl;
    }

    return (resultsDir / filename).string();
}

std::vector<int> GenerateIntVector(size_t size, int minVal, int maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(minVal, maxVal);

    std::vector<int> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<double> GenerateDoubleVector(size_t size, double minVal, double maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(minVal, maxVal);

    std::vector<double> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<std::string> GenerateStringVector(size_t size, int minStringSize, int maxStringSize)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> len_dist(minStringSize, maxStringSize);
    std::uniform_int_distribution<> char_dist(97, 122);

    std::vector<std::string> result(size);
    for (auto& str : result)
    {
        size_t len = len_dist(gen);
        str.resize(len);
        for (auto& c : str)
        {
            c = char_dist(gen);
        }
    }

    return result;
}

class CTestCase
{
public:
    explicit CTestCase(const std::string& name, std::function<int()> test) :
        m_name(name),
        m_test(std::move(test))
    {
    }

    const std::string& GetName() const
    {
        return m_name;
    }

    int operator()() const
    {
        return m_test();
    }

private:
    const std::string m_name;
    const std::function<int()> m_test;
};

struct TestResult
{
    std::string testName;
    std::string algorithmName;
    long long durationMicroseconds = 0;
    bool passed = false;
};

class CResultWriter
{
public:
    explicit CResultWriter(const std::string& filename) : m_filename(filename)
    {
        std::ofstream file(m_filename, std::ios::trunc);
        if (file.is_open())
        {
            std::cout << "----------------------------------------" << std::endl;
            std::cout << "Results file: " << m_filename << std::endl;
            std::cout << "----------------------------------------" << std::endl;

            file << "Test Results Report\n";
            file << "===================\n";

            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            file << "Generated: " << std::ctime(&time_t);
            file << "\n";
            file.close();
        }
        else
        {
            std::cerr << "ERROR: Cannot create results file: " << m_filename << std::endl;
        }
    }

    void WriteResult(const TestResult& result)
    {
        std::ofstream file(m_filename, std::ios::app);
        if (file.is_open())
        {
            file << "Test: " << result.testName << "\n";
            file << "  Algorithm: " << result.algorithmName << "\n";
            file << "  Duration: " << result.durationMicroseconds << " microseconds\n";
            file << "  Status: " << (result.passed ? "PASSED" : "FAILED") << "\n";
            file << "  " << std::string(50, '-') << "\n";
            file.close();
        }
        else
        {
            std::cerr << "Warning: Could not open results file: " << m_filename << std::endl;
        }
    }

private:
    std::string m_filename;
};

class CFixture
{
public:
    void AddTest(const CTestCase& test)
    {
        m_tests.push_back(test);
    }

    void Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (size_t i = 0; i < m_tests.size(); ++i)
        {
            const auto& test = m_tests[i];
            try
            {
                std::cout << "----------------------------------------" << std::endl;
                std::cout << "Test: " << test.GetName() << std::endl;
                std::cout << "----------------------------------------" << std::endl;
                const auto result = test();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test completed successfully" << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test returned: " << result << std::endl;
                }
                std::cout << std::endl;
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Exception: " << e.what() << std::endl;
                std::cout << std::endl;
            }
        }
        std::cout << "----------------------------------------" << std::endl;
        std::cout << "RESULTS: " << m_passed << " passed, " << m_failed << " failed" << std::endl;
        std::cout << "----------------------------------------" << std::endl;
    }

private:
    std::vector<CTestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

template<typename T>
void TestSortingAlgorithm(const std::string& algorithmName,
    std::vector<T> vec,
    void (*sortFunc)(std::vector<T>&),
    const std::string& testName,
    CResultWriter& writer)
{
    auto start = std::chrono::high_resolution_clock::now();

    try
    {
        sortFunc(vec);

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        TestResult result;
        result.testName = testName;
        result.algorithmName = algorithmName;
        result.durationMicroseconds = duration;
        result.passed = true;

        writer.WriteResult(result);

        std::cout << "  " << algorithmName << ": " << duration << " microseconds" << std::endl;
    }
    catch (const std::exception& e)
    {
        TestResult result;
        result.testName = testName;
        result.algorithmName = algorithmName;
        result.durationMicroseconds = 0;
        result.passed = false;

        writer.WriteResult(result);

        std::cout << "  " << algorithmName << ": FAILED - " << e.what() << std::endl;
    }
}

template<typename T>
int RunSortingBenchmark(const std::string& testName,
    std::vector<T> originalVec,
    const std::string& resultsFile)
{
    std::string fullPath = GetTestResultsPath(resultsFile);
    CResultWriter writer(fullPath);

    std::cout << "\nBenchmarking: " << testName << std::endl;
    std::cout << "Vector size: " << originalVec.size() << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    // Test Bubble Sort
    auto vec1 = originalVec;
    TestSortingAlgorithm("BubbleSortClassic", vec1,
        NBenchmark::BubbleSortClassic<T>, testName, writer);

    // Test Odd-Even Sort
    auto vec2 = originalVec;
    TestSortingAlgorithm("OddEvenSort", vec2,
        NBenchmark::OddEvenSort<T>, testName, writer);

    // Test Heap Sort
    auto vec3 = originalVec;
    TestSortingAlgorithm("HeapSort", vec3,
        NBenchmark::HeapSort<T>, testName, writer);

    // Test Standard Sort (baseline)
    auto vec4 = originalVec;
    TestSortingAlgorithm("StdSort", vec4,
        NBenchmark::StdSort<T>, testName, writer);

    std::cout << std::endl;
    return 0;
}

int TestIntVector(size_t size, int minVal, int maxVal)
{
    auto vec = GenerateIntVector(size, minVal, maxVal);
    std::string testName = "IntVector(" + ToString(size) + ", " +
        ToString(minVal) + ", " + ToString(maxVal) + ")";
    return RunSortingBenchmark(testName, vec, "int_benchmark_results.txt");
}

int TestDoubleVector(size_t size, double minVal, double maxVal)
{
    auto vec = GenerateDoubleVector(size, minVal, maxVal);
    std::string testName = "DoubleVector(" + ToString(size) + ", " +
        ToString(minVal) + ", " + ToString(maxVal) + ")";
    return RunSortingBenchmark(testName, vec, "double_benchmark_results.txt");
}

int TestStringVector(size_t size, int minStringSize, int maxStringSize)
{
    auto vec = GenerateStringVector(size, minStringSize, maxStringSize);
    std::string testName = "StringVector(" + ToString(size) + ", " +
        ToString(minStringSize) + ", " + ToString(maxStringSize) + ")";
    return RunSortingBenchmark(testName, vec, "string_benchmark_results.txt");
}

int Test1()
{
    return TestIntVector(1000, 0, 1000);
}

int Test2()
{
    return TestIntVector(5000, 0, 1000);
}

int Test3()
{
    return TestIntVector(100, 10000000, 100000000);
}

int Test4()
{
    return TestDoubleVector(1000, 0.0, 1000.0);
}

int Test5()
{
    return TestStringVector(1000, 5, 20);
}

int Test6()
{
    return TestStringVector(500, 10, 50);
}

int main()
{
    std::cout << "SORTING ALGORITHMS BENCHMARK" << std::endl;
    std::cout << "Current path: " << std::filesystem::current_path() << std::endl;
    std::cout << "========================================" << std::endl;

    CFixture f;

    // Integer vector tests
    f.AddTest(CTestCase("Int Test1 (size: 1000, range: 0-1000)", Test1));
    f.AddTest(CTestCase("Int Test2 (size: 5000, range: 0-1000)", Test2));
    f.AddTest(CTestCase("Int Test3 (size: 100, range: 10M-100M)", Test3));

    // Double vector tests
    f.AddTest(CTestCase("Double Test (size: 1000, range: 0-1000)", Test4));

    // String vector tests
    f.AddTest(CTestCase("String Test1 (size: 1000, string length: 5-20)", Test5));
    f.AddTest(CTestCase("String Test2 (size: 500, string length: 10-50)", Test6));

    f.Run();

    std::cout << "\n========================================" << std::endl;
    std::cout << "Benchmark results saved to folder: TestResults/" << std::endl;
    std::cout << "  - int_benchmark_results.txt" << std::endl;
    std::cout << "  - double_benchmark_results.txt" << std::endl;
    std::cout << "  - string_benchmark_results.txt" << std::endl;

    std::cout << "\nPress Enter to exit...";
    std::cin.get();

    return 0;
}