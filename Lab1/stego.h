#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <bitset>
#include <cstring>
#include <limits>
#include <tuple>
#include <algorithm>
#include <zlib.h>

// Структура для представления точки в 3D пространстве
struct Point {
    float x, y, z;
};

// Структура для представления треугольника в STL
struct Triangle {
    Point normal;
    Point vertices[3];
    uint16_t attribute;
};

class STLSteganography {
private:
    std::vector<Triangle> triangles;
    char header[80] = { 0 };

    // Параметры для распределения по уровням
    bool useLevels = false;
    float minZ = 0.0f;
    float maxZ = 0.0f;
    int numLevels = 1;
    std::vector<bool> activeLevels;

    // LCG параметры
    uint32_t lcgMultiplier = 1664525;
    uint32_t lcgIncrement = 1013904223;
    uint32_t lcgModulus = 4294967295; // 2^32 - 1

public:
    // Чтение бинарного STL файла
    bool readSTL(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file) {
            std::cerr << "Ошибка при открытии файла: " << filename << std::endl;
            return false;
        }

        file.read(header, 80);

        uint32_t triangleCount;
        file.read(reinterpret_cast<char*>(&triangleCount), sizeof(triangleCount));

        triangles.resize(static_cast<size_t>(triangleCount));

        for (size_t i = 0; i < triangleCount; i++) {
            file.read(reinterpret_cast<char*>(&triangles[i].normal), sizeof(Point));
            for (int j = 0; j < 3; j++) {
                file.read(reinterpret_cast<char*>(&triangles[i].vertices[j]), sizeof(Point));
            }
            file.read(reinterpret_cast<char*>(&triangles[i].attribute), sizeof(uint16_t));
        }

        file.close();
        std::cout << "Найдено " << triangleCount << " треугольников в " << filename << std::endl;
        return true;
    }

    // Запись бинарного STL файла
    bool writeSTL(const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            std::cerr << "Ошибка при создании файла: " << filename << std::endl;
            return false;
        }

        file.write(header, 80);

        uint32_t triangleCount = static_cast<uint32_t>(triangles.size());
        file.write(reinterpret_cast<char*>(&triangleCount), sizeof(triangleCount));

        for (const auto& triangle : triangles) {
            file.write(reinterpret_cast<const char*>(&triangle.normal), sizeof(Point));
            for (int j = 0; j < 3; j++) {
                file.write(reinterpret_cast<const char*>(&triangle.vertices[j]), sizeof(Point));
            }
            file.write(reinterpret_cast<const char*>(&triangle.attribute), sizeof(uint16_t));
        }

        file.close();
        std::cout << "Записано " << triangleCount << " треугольников в " << filename << std::endl;
        return true;
    }

    // Единая функция LCG
    uint32_t lcgNext(uint32_t& seed) const {
        seed = (lcgMultiplier * seed + lcgIncrement) % lcgModulus;
        return seed;
    }

    // Генерация детерминированной перестановки на основе seed
    std::vector<size_t> generatePermutation(size_t n, uint32_t seed) const {
        std::vector<size_t> indices(n);
        for (size_t i = 0; i < n; i++) {
            indices[i] = i;
        }

        uint32_t tempSeed = seed;
        for (size_t i = n - 1; i > 0; i--) {
            uint32_t j = lcgNext(tempSeed) % (i + 1);
            std::swap(indices[i], indices[j]);
        }

        return indices;
    }

private:
    // Преобразование float в int для манипуляции битами
    uint32_t floatToInt(float f) {
        uint32_t result;
        std::memcpy(&result, &f, sizeof(f));
        return result;
    }

    // Преобразование int обратно в float
    float intToFloat(uint32_t i) {
        float result;
        std::memcpy(&result, &i, sizeof(i));
        return result;
    }

    // Установка LSB байта
    uint8_t setLSB(uint8_t byte, bool bit) {
        return (byte & 0xFE) | (bit ? 1 : 0);
    }

    // Получение LSB байта
    bool getLSB(uint8_t byte) {
        return (byte & 1) != 0;
    }

    // Сжатие данных с использованием zlib
    std::vector<uint8_t> compressData(const std::string& data, int compressionLevel = Z_BEST_COMPRESSION) {
        if (data.length() < 20) {
            std::cout << "Слишком короткое сообщение, сжание не применяется" << std::endl;
            std::vector<uint8_t> uncompressed;
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.insert(uncompressed.end(), data.begin(), data.end());
            return uncompressed;
        }

        uLongf compressedSize = compressBound(data.length());
        std::vector<uint8_t> compressed(compressedSize + 4);

        uint32_t originalSize = static_cast<uint32_t>(data.length());
        compressed[0] = (originalSize >> 24) & 0xFF;
        compressed[1] = (originalSize >> 16) & 0xFF;
        compressed[2] = (originalSize >> 8) & 0xFF;
        compressed[3] = originalSize & 0xFF;

        int result = compress2(compressed.data() + 4, &compressedSize,
            reinterpret_cast<const Bytef*>(data.data()),
            data.length(), compressionLevel);

        if (result != Z_OK) {
            std::cerr << "Сжатие завершилось с ошибкой: " << result << std::endl;
            return std::vector<uint8_t>();
        }

        compressed.resize(compressedSize + 4);

        if (compressed.size() >= data.length() + 4) {
            std::cout << "Сжатие не эффективно, используется несжатое сообщение" << std::endl;
            std::vector<uint8_t> uncompressed;
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.push_back(0xFF);
            uncompressed.insert(uncompressed.end(), data.begin(), data.end());
            return uncompressed;
        }

        std::cout << "Успешное сжатие: " << data.length() << " -> " << compressed.size()
            << " байтов (" << (compressed.size() * 100.0 / data.length()) << "%)" << std::endl;

        return compressed;
    }

    // Распаковка данных с использованием zlib
    std::string decompressData(const std::vector<uint8_t>& compressedData) {
        if (compressedData.size() < 4) {
            std::cerr << "Неверный формат сжатой информации (слишком короткое сообщение)" << std::endl;
            return "";
        }

        if (compressedData[0] == 0xFF && compressedData[1] == 0xFF &&
            compressedData[2] == 0xFF && compressedData[3] == 0xFF) {
            if (compressedData.size() <= 4) {
                return "";
            }
            std::string result(compressedData.begin() + 4, compressedData.end());
            std::cout << "Используется несжатая информация (размер: " << result.length() << " символов)" << std::endl;
            return result;
        }

        uint32_t originalSize = (compressedData[0] << 24) |
            (compressedData[1] << 16) |
            (compressedData[2] << 8) |
            compressedData[3];

        std::vector<uint8_t> decompressed(originalSize);
        uLongf decompressedSize = originalSize;

        int result = uncompress(decompressed.data(), &decompressedSize,
            compressedData.data() + 4, compressedData.size() - 4);

        if (result != Z_OK) {
            std::cerr << "Декомпрессия завершилась с ошибкой: " << result << std::endl;
            return "";
        }

        if (decompressedSize != originalSize) {
            std::cerr << "Ошибка при декомпрессии данных: ожидаемый размер: " << originalSize
                << ", размер полученной информации: " << decompressedSize << std::endl;
        }

        return std::string(decompressed.begin(), decompressed.end());
    }

    // Преобразование вектора байт в вектор битов
    std::vector<bool> bytesToBits(const std::vector<uint8_t>& data) {
        std::vector<bool> bits;
        bits.reserve(data.size() * 8);

        for (uint8_t byte : data) {
            for (int i = 0; i < 8; i++) {
                bits.push_back((byte >> i) & 1);
            }
        }

        return bits;
    }

    // Преобразование вектора битов в вектор байт
    std::vector<uint8_t> bitsToBytes(const std::vector<bool>& bits) {
        std::vector<uint8_t> bytes;
        bytes.reserve(bits.size() / 8 + 1);

        for (size_t i = 0; i < bits.size(); i += 8) {
            uint8_t byte = 0;
            for (int j = 0; j < 8 && i + j < bits.size(); j++) {
                if (bits[i + j]) {
                    byte |= (1 << j);
                }
            }
            bytes.push_back(byte);
        }

        return bytes;
    }

    // Добавление размера данных в битовый поток
    void embedSizeHeader(std::vector<bool>& bits, uint32_t size) {
        for (int i = 0; i < 32; i++) {
            bits.push_back((size >> i) & 1);
        }
    }

    // Извлечение размера из битового потока
    uint32_t extractSizeHeader(const std::vector<bool>& bits, size_t& position) {
        uint32_t size = 0;
        for (int i = 0; i < 32; i++) {
            if (bits[position + i]) {
                size |= (1 << i);
            }
        }
        position += 32;
        return size;
    }

    // Внедрение битов в координату
    void embedBitsAtPosition(std::vector<bool>& bits, float& coordinate, size_t& bitIndex) {
        if (bitIndex < bits.size()) {
            uint32_t intCoord = floatToInt(coordinate);
            auto bytes = reinterpret_cast<uint8_t*>(&intCoord);
            bytes[0] = setLSB(bytes[0], bits[bitIndex++]);
            coordinate = intToFloat(intCoord);
        }
    }

public:
    // Внедрение сообщения в координаты методом LSB
    bool embedMessage(const std::string& message) {
        std::vector<bool> messageBits;
        for (char c : message) {
            for (int i = 0; i < 8; i++) {
                messageBits.push_back((c >> i) & 1);
            }
        }

        for (int i = 0; i < 8; i++) {
            messageBits.push_back(false);
        }

        size_t bitIndex = 0;
        size_t totalBits = messageBits.size();

        for (auto& triangle : triangles) {
            for (int i = 0; i < 3; i++) {
                Point& vertex = triangle.vertices[i];

                if (bitIndex < totalBits) {
                    uint32_t intX = floatToInt(vertex.x);
                    auto bytesX = reinterpret_cast<uint8_t*>(&intX);
                    bytesX[0] = setLSB(bytesX[0], messageBits[bitIndex++]);
                    vertex.x = intToFloat(intX);
                }

                if (bitIndex < totalBits) {
                    uint32_t intY = floatToInt(vertex.y);
                    auto bytesY = reinterpret_cast<uint8_t*>(&intY);
                    bytesY[0] = setLSB(bytesY[0], messageBits[bitIndex++]);
                    vertex.y = intToFloat(intY);
                }

                if (bitIndex < totalBits) {
                    uint32_t intZ = floatToInt(vertex.z);
                    auto bytesZ = reinterpret_cast<uint8_t*>(&intZ);
                    bytesZ[0] = setLSB(bytesZ[0], messageBits[bitIndex++]);
                    vertex.z = intToFloat(intZ);
                }

                if (bitIndex >= totalBits) break;
            }
            if (bitIndex >= totalBits) break;
        }

        if (bitIndex < totalBits) {
            std::cerr << "Слишком длинное сообщение для внедрения. Только "
                << bitIndex << " бит внедрены из " << totalBits << std::endl;
            return false;
        }

        std::cout << "Успешно внедрено " << message.length() << " символов ("
            << totalBits << " бит)" << std::endl;
        return true;
    }

    // Извлечение сообщения из координат
    std::string extractMessage() {
        std::vector<bool> extractedBits;
        std::string result;

        for (const auto& triangle : triangles) {
            for (int i = 0; i < 3; i++) {
                const Point& vertex = triangle.vertices[i];

                uint32_t intX = floatToInt(vertex.x);
                auto bytesX = reinterpret_cast<const uint8_t*>(&intX);
                extractedBits.push_back(getLSB(bytesX[0]));

                uint32_t intY = floatToInt(vertex.y);
                auto bytesY = reinterpret_cast<const uint8_t*>(&intY);
                extractedBits.push_back(getLSB(bytesY[0]));

                uint32_t intZ = floatToInt(vertex.z);
                auto bytesZ = reinterpret_cast<const uint8_t*>(&intZ);
                extractedBits.push_back(getLSB(bytesZ[0]));
            }
        }

        for (size_t i = 0; i + 8 <= extractedBits.size(); i += 8) {
            char c = 0;
            for (int j = 0; j < 8; j++) {
                if (extractedBits[i + j]) {
                    c |= (1 << j);
                }
            }

            if (c == 0) {
                break;
            }

            result += c;
        }

        std::cout << "Извлечено " << result.length() << " символов" << std::endl;
        return result;
    }

    // Получение информации о емкости внедрения
    void printCapacity() {
        size_t totalVertices = triangles.size() * 3;
        size_t totalBits = totalVertices * 3;
        size_t totalBytes = totalBits / 8;

        std::cout << "Содержимое STL файла:" << std::endl;
        std::cout << "  Полигоны: " << triangles.size() << std::endl;
        std::cout << "  Вершины: " << totalVertices << std::endl;
        std::cout << "  Доступные биты: " << totalBits << std::endl;
    }

    void analyzeZLevels() {
        if (triangles.empty()) return;

        minZ = triangles[0].vertices[0].z;
        maxZ = triangles[0].vertices[0].z;

        for (const auto& triangle : triangles) {
            for (int i = 0; i < 3; i++) {
                float z = triangle.vertices[i].z;
                if (z < minZ) minZ = z;
                if (z > maxZ) maxZ = z;
            }
        }

        std::cout << "Диапазон координаты Z: " << minZ << " to " << maxZ << std::endl;
    }

    // Установка распределения по уровням
    void setLevelDistribution(int levels, const std::vector<bool>& levelsMask) {
        if (levels <= 0) {
            useLevels = false;
            return;
        }

        numLevels = levels;
        activeLevels = levelsMask;
        useLevels = true;

        std::cout << "Задано количество уровней: " << levels << std::endl;
        std::cout << "Активные уровни: ";
        for (bool active : activeLevels) {
            std::cout << (active ? "1" : "0") << " ";
        }
        std::cout << std::endl;
    }

    // Проверка, принадлежит ли треугольник активному уровню
    bool isTriangleInActiveLevel(const Triangle& triangle) {
        if (!useLevels) return true;

        float avgZ = (triangle.vertices[0].z + triangle.vertices[1].z + triangle.vertices[2].z) / 3.0f;
        float levelHeight = (maxZ - minZ) / numLevels;
        int level = static_cast<int>((avgZ - minZ) / levelHeight);
        level = std::max(0, std::min(numLevels - 1, level));

        return activeLevels[level];
    }

    // Внедрение сообщения с учетом уровней
    bool embedMessageWithLevels(const std::string& message) {
        std::vector<bool> messageBits;
        for (char c : message) {
            for (int i = 0; i < 8; i++) {
                messageBits.push_back((c >> i) & 1);
            }
        }

        for (int i = 0; i < 8; i++) {
            messageBits.push_back(false);
        }

        size_t bitIndex = 0;
        size_t totalBits = messageBits.size();
        size_t usedTriangles = 0;

        for (auto& triangle : triangles) {
            if (!isTriangleInActiveLevel(triangle)) continue;

            usedTriangles++;
            for (int i = 0; i < 3; i++) {
                Point& vertex = triangle.vertices[i];

                if (bitIndex < totalBits) {
                    uint32_t intX = floatToInt(vertex.x);
                    auto bytesX = reinterpret_cast<uint8_t*>(&intX);
                    bytesX[0] = setLSB(bytesX[0], messageBits[bitIndex++]);
                    vertex.x = intToFloat(intX);
                }

                if (bitIndex < totalBits) {
                    uint32_t intY = floatToInt(vertex.y);
                    auto bytesY = reinterpret_cast<uint8_t*>(&intY);
                    bytesY[0] = setLSB(bytesY[0], messageBits[bitIndex++]);
                    vertex.y = intToFloat(intY);
                }

                if (bitIndex < totalBits) {
                    uint32_t intZ = floatToInt(vertex.z);
                    auto bytesZ = reinterpret_cast<uint8_t*>(&intZ);
                    bytesZ[0] = setLSB(bytesZ[0], messageBits[bitIndex++]);
                    vertex.z = intToFloat(intZ);
                }

                if (bitIndex >= totalBits) break;
            }
            if (bitIndex >= totalBits) break;
        }

        if (bitIndex < totalBits) {
            std::cerr << "Сообщение слишком длинное для выбранных уровней. Только "
                << bitIndex << " бит внедрено из " << totalBits << std::endl;
            std::cerr << "Использовано " << usedTriangles << " треугольников из " << triangles.size() << std::endl;
            return false;
        }

        std::cout << "Успешно внедрено " << message.length() << " символов ("
            << totalBits << " бит)" << std::endl;
        std::cout << "Использовано " << usedTriangles << " треугольников из активных уровней" << std::endl;
        return true;
    }

    // Извлечение сообщения с учетом уровней
    std::string extractMessageWithLevels() {
        std::vector<bool> extractedBits;
        std::string result;

        for (const auto& triangle : triangles) {
            if (!isTriangleInActiveLevel(triangle)) continue;

            for (int i = 0; i < 3; i++) {
                const Point& vertex = triangle.vertices[i];

                uint32_t intX = floatToInt(vertex.x);
                auto bytesX = reinterpret_cast<const uint8_t*>(&intX);
                extractedBits.push_back(getLSB(bytesX[0]));

                uint32_t intY = floatToInt(vertex.y);
                auto bytesY = reinterpret_cast<const uint8_t*>(&intY);
                extractedBits.push_back(getLSB(bytesY[0]));

                uint32_t intZ = floatToInt(vertex.z);
                auto bytesZ = reinterpret_cast<const uint8_t*>(&intZ);
                extractedBits.push_back(getLSB(bytesZ[0]));
            }
        }

        for (size_t i = 0; i + 8 <= extractedBits.size(); i += 8) {
            char c = 0;
            for (int j = 0; j < 8; j++) {
                if (extractedBits[i + j]) {
                    c |= (1 << j);
                }
            }

            if (c == 0) {
                break;
            }

            result += c;
        }

        std::cout << "Извлечено " << result.length() << " символов из активных уровней" << std::endl;
        return result;
    }

    // Получение информации о емкости по уровням
    void printLevelCapacity() {
        if (!useLevels) {
            analyzeZLevels();
        }

        std::vector<int> trianglesPerLevel(numLevels, 0);

        for (const auto& triangle : triangles) {
            float avgZ = (triangle.vertices[0].z + triangle.vertices[1].z + triangle.vertices[2].z) / 3.0f;
            float levelHeight = (maxZ - minZ) / numLevels;
            int level = static_cast<int>((avgZ - minZ) / levelHeight);
            level = std::max(0, std::min(numLevels - 1, level));
            trianglesPerLevel[level]++;
        }

        std::cout << "\nАнализ распределения по уровням модели:" << std::endl;
        std::cout << "Диапазон Z координат: " << minZ << " to " << maxZ << std::endl;
        std::cout << "Высота уровня: " << (maxZ - minZ) / numLevels << std::endl;

        for (int i = 0; i < numLevels; i++) {
            float levelMin = minZ + i * (maxZ - minZ) / numLevels;
            float levelMax = minZ + (i + 1) * (maxZ - minZ) / numLevels;

            std::cout << "Уровень " << i << " (Z: " << levelMin << " - " << levelMax << "): "
                << trianglesPerLevel[i] << " полигонов, "
                << trianglesPerLevel[i] * 3 * 3 << " бит, "
                << (activeLevels[i] ? " [ACTIVE]" : " [INACTIVE]")
                << std::endl;
        }

        size_t activeTriangles = 0;
        for (int i = 0; i < numLevels; i++) {
            if (activeLevels[i]) {
                activeTriangles += trianglesPerLevel[i];
            }
        }

        std::cout << "\nИтоговая вместимость: " << activeTriangles * 3 * 3 << " бит, "
            << std::endl;
    }

    // Внедрение сообщения со случайным распределением
    bool embedMessageRandom(const std::string& message, bool useLevelsFlag = false, uint32_t seed = 12345) {
        std::vector<bool> messageBits;
        for (char c : message) {
            for (int i = 0; i < 8; i++) {
                messageBits.push_back((c >> i) & 1);
            }
        }

        for (int i = 0; i < 8; i++) {
            messageBits.push_back(false);
        }

        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (useLevelsFlag && !isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        if (availablePositions.empty()) {
            std::cerr << "Нет доступных позиций для внедрения" << std::endl;
            return false;
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        size_t bitIndex = 0;
        size_t totalBits = messageBits.size();

        if (availablePositions.size() < totalBits) {
            std::cerr << "Не достаточно позиций для сообщения! Доступно: "
                << availablePositions.size() << ", необходимо: " << totalBits << std::endl;
            return false;
        }

        for (size_t i = 0; i < permutation.size() && bitIndex < totalBits; i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            Point& vertex = triangles[triIdx].vertices[vertIdx];
            float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<uint8_t*>(&intCoord);
                bytes[0] = setLSB(bytes[0], messageBits[bitIndex++]);
                *coordinate = intToFloat(intCoord);
            }
        }

        std::cout << "Успешно внедрено " << message.length() << " символов ("
            << totalBits << " бит) со случайным распределением" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;
        std::cout << "Использовано " << bitIndex << " позиций из " << availablePositions.size() << " доступных" << std::endl;
        return true;
    }

    // Извлечение сообщения со случайным распределением
    std::string extractMessageRandom(bool useLevelsFlag = false, uint32_t seed = 12345) {
        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (useLevelsFlag && !isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        std::vector<bool> extractedBits;

        for (size_t i = 0; i < permutation.size(); i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            const Point& vertex = triangles[triIdx].vertices[vertIdx];
            const float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<const uint8_t*>(&intCoord);
                extractedBits.push_back(getLSB(bytes[0]));
            }
        }

        std::string result;
        for (size_t i = 0; i + 8 <= extractedBits.size(); i += 8) {
            char c = 0;
            for (int j = 0; j < 8; j++) {
                if (extractedBits[i + j]) {
                    c |= (1 << j);
                }
            }

            if (c == 0) {
                break;
            }

            result += c;
        }

        std::cout << "Извлечено " << result.length() << " символов со случайным распределением" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;
        return result;
    }

    // Внедрение сжатого сообщения (базовая версия)
    bool embedMessageCompressed(const std::string& message, int compressionLevel = Z_BEST_COMPRESSION) {
        std::vector<uint8_t> compressedData = compressData(message, compressionLevel);
        if (compressedData.empty()) {
            std::cerr << "Ошибка при сжатии" << std::endl;
            return false;
        }

        std::vector<bool> messageBits = bytesToBits(compressedData);
        std::vector<bool> allBits;

        embedSizeHeader(allBits, static_cast<uint32_t>(messageBits.size()));
        allBits.insert(allBits.end(), messageBits.begin(), messageBits.end());

        size_t bitIndex = 0;
        size_t totalBits = allBits.size();

        for (auto& triangle : triangles) {
            for (int i = 0; i < 3; i++) {
                Point& vertex = triangle.vertices[i];

                embedBitsAtPosition(allBits, vertex.x, bitIndex);
                embedBitsAtPosition(allBits, vertex.y, bitIndex);
                embedBitsAtPosition(allBits, vertex.z, bitIndex);

                if (bitIndex >= totalBits) break;
            }
            if (bitIndex >= totalBits) break;
        }

        if (bitIndex < totalBits) {
            std::cerr << "Сжатое сообщение слишком большое для встраивания" << std::endl;
            return false;
        }

        std::cout << "Успешно внедрено: " << message.length()
            << " символов -> " << compressedData.size() << " бит ("
            << (compressedData.size() * 100.0 / message.length()) << "%)" << std::endl;
        return true;
    }

    // Извлечение сжатого сообщения (базовая версия)
    std::string extractMessageCompressed() {
        std::vector<bool> extractedBits;

        for (const auto& triangle : triangles) {
            for (int i = 0; i < 3; i++) {
                const Point& vertex = triangle.vertices[i];

                uint32_t intX = floatToInt(vertex.x);
                auto bytesX = reinterpret_cast<const uint8_t*>(&intX);
                extractedBits.push_back(getLSB(bytesX[0]));

                uint32_t intY = floatToInt(vertex.y);
                auto bytesY = reinterpret_cast<const uint8_t*>(&intY);
                extractedBits.push_back(getLSB(bytesY[0]));

                uint32_t intZ = floatToInt(vertex.z);
                auto bytesZ = reinterpret_cast<const uint8_t*>(&intZ);
                extractedBits.push_back(getLSB(bytesZ[0]));
            }
        }

        if (extractedBits.size() < 32) {
            std::cerr << "Не достаточно бит извлечено" << std::endl;
            return "";
        }

        size_t pos = 0;
        uint32_t dataSize = extractSizeHeader(extractedBits, pos);

        if (extractedBits.size() < pos + dataSize) {
            std::cerr << "Не достаточно бит. Необходимо " << dataSize
                << ", получено " << (extractedBits.size() - pos) << std::endl;
            return "";
        }

        std::vector<bool> dataBits(extractedBits.begin() + pos,
            extractedBits.begin() + pos + dataSize);

        std::vector<uint8_t> compressedData = bitsToBytes(dataBits);
        std::string decompressedMessage = decompressData(compressedData);

        if (decompressedMessage.empty()) {
            std::cerr << "Ошибка при декомпрессии" << std::endl;
            return "";
        }

        std::cout << "Успешно извлечено сообщение: "
            << decompressedMessage.length() << " символов" << std::endl;

        return decompressedMessage;
    }

    // Внедрение сжатого сообщения со случайным распределением
    bool embedMessageRandomCompressed(const std::string& message, bool useLevelsFlag = false,
        uint32_t seed = 12345, int compressionLevel = Z_BEST_COMPRESSION) {
        std::vector<uint8_t> compressedData = compressData(message, compressionLevel);
        if (compressedData.empty()) {
            std::cerr << "Ошибка при сжатии сообщения" << std::endl;
            return false;
        }

        std::vector<bool> messageBits = bytesToBits(compressedData);
        std::vector<bool> allBits;

        embedSizeHeader(allBits, static_cast<uint32_t>(messageBits.size()));
        allBits.insert(allBits.end(), messageBits.begin(), messageBits.end());

        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (useLevelsFlag && !isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        if (availablePositions.empty()) {
            std::cerr << "Не достаточно позиций для встраивания" << std::endl;
            return false;
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        size_t bitIndex = 0;
        size_t totalBits = allBits.size();

        if (availablePositions.size() < totalBits) {
            std::cerr << "Не достаточно позиций для сжатого сообщения! Доступно: "
                << availablePositions.size() << ", необходимо: " << totalBits << std::endl;
            return false;
        }

        for (size_t i = 0; i < permutation.size() && bitIndex < totalBits; i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            Point& vertex = triangles[triIdx].vertices[vertIdx];
            float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate && bitIndex < totalBits) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<uint8_t*>(&intCoord);
                bytes[0] = setLSB(bytes[0], allBits[bitIndex++]);
                *coordinate = intToFloat(intCoord);
            }
        }

        std::cout << "Успешно внедрено сжатое сообщение со случайным распределением: "
            << message.length() << " символов -> "
            << (compressedData.size() * 100.0 / message.length()) << "%)" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;
        return true;
    }

    // Извлечение сжатого сообщения со случайным распределением
    std::string extractMessageRandomCompressed(bool useLevelsFlag = false, uint32_t seed = 12345) {
        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (useLevelsFlag && !isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        std::vector<bool> extractedBits;

        for (size_t i = 0; i < permutation.size(); i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            const Point& vertex = triangles[triIdx].vertices[vertIdx];
            const float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<const uint8_t*>(&intCoord);
                extractedBits.push_back(getLSB(bytes[0]));
            }
        }

        if (extractedBits.size() < 32) {
            std::cerr << "Не достаточно бит извлечено" << std::endl;
            return "";
        }

        size_t pos = 0;
        uint32_t dataSize = extractSizeHeader(extractedBits, pos);

        if (extractedBits.size() < pos + dataSize) {
            std::cerr << "Не достаточно бит. Необходимо " << dataSize
                << ", получено " << (extractedBits.size() - pos) << std::endl;
            return "";
        }

        std::vector<bool> dataBits(extractedBits.begin() + pos,
            extractedBits.begin() + pos + dataSize);

        std::vector<uint8_t> compressedData = bitsToBytes(dataBits);
        std::string decompressedMessage = decompressData(compressedData);

        if (decompressedMessage.empty()) {
            std::cerr << "Ошибка при декомпрессии" << std::endl;
            return "";
        }

        std::cout << "Успешно извлечено сжатое сообщение со случайным распределением: "
            << decompressedMessage.length() << " chars" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;

        return decompressedMessage;
    }

    // Внедрение сжатого сообщения с распределением по уровням
    bool embedMessageCompressedWithLevels(const std::string& message, int compressionLevel = Z_BEST_COMPRESSION) {
        if (!useLevels) {
            std::cerr << "Уровни не заданы" << std::endl;
            return false;
        }

        std::vector<uint8_t> compressedData = compressData(message, compressionLevel);
        if (compressedData.empty()) {
            std::cerr << "Ошибка при сжатии" << std::endl;
            return false;
        }

        std::vector<bool> messageBits = bytesToBits(compressedData);
        std::vector<bool> allBits;

        embedSizeHeader(allBits, static_cast<uint32_t>(messageBits.size()));
        allBits.insert(allBits.end(), messageBits.begin(), messageBits.end());

        size_t bitIndex = 0;
        size_t totalBits = allBits.size();
        size_t usedTriangles = 0;

        for (auto& triangle : triangles) {
            if (!isTriangleInActiveLevel(triangle)) continue;

            usedTriangles++;
            for (int i = 0; i < 3; i++) {
                Point& vertex = triangle.vertices[i];

                embedBitsAtPosition(allBits, vertex.x, bitIndex);
                embedBitsAtPosition(allBits, vertex.y, bitIndex);
                embedBitsAtPosition(allBits, vertex.z, bitIndex);

                if (bitIndex >= totalBits) break;
            }
            if (bitIndex >= totalBits) break;
        }

        if (bitIndex < totalBits) {
            std::cerr << "Сжатое сообщение слижком большое для выбранных уровней. Только "
                << bitIndex << " бит внедрено из " << totalBits << std::endl;
            std::cerr << "Использовано " << usedTriangles << " полигонов из " << triangles.size() << std::endl;
            return false;
        }

        std::cout << "Успешно внедрено сжатое сообщение с распределением по уровням: "
            << message.length() << " символов -> "
            << (compressedData.size() * 100.0 / message.length()) << "%)" << std::endl;
        std::cout << "Использовано " << usedTriangles << " полигонов из активных уровней" << std::endl;
        return true;
    }

    // Извлечение сжатого сообщения с распределением по уровням
    std::string extractMessageCompressedWithLevels() {
        if (!useLevels) {
            std::cerr << "Уровни не заданы" << std::endl;
            return "";
        }

        std::vector<bool> extractedBits;

        for (const auto& triangle : triangles) {
            if (!isTriangleInActiveLevel(triangle)) continue;

            for (int i = 0; i < 3; i++) {
                const Point& vertex = triangle.vertices[i];

                uint32_t intX = floatToInt(vertex.x);
                auto bytesX = reinterpret_cast<const uint8_t*>(&intX);
                extractedBits.push_back(getLSB(bytesX[0]));

                uint32_t intY = floatToInt(vertex.y);
                auto bytesY = reinterpret_cast<const uint8_t*>(&intY);
                extractedBits.push_back(getLSB(bytesY[0]));

                uint32_t intZ = floatToInt(vertex.z);
                auto bytesZ = reinterpret_cast<const uint8_t*>(&intZ);
                extractedBits.push_back(getLSB(bytesZ[0]));
            }
        }

        if (extractedBits.size() < 32) {
            std::cerr << "Не достаточно бит для заголовка" << std::endl;
            return "";
        }

        size_t pos = 0;
        uint32_t dataSize = extractSizeHeader(extractedBits, pos);

        if (extractedBits.size() < pos + dataSize) {
            std::cerr << "Недостаточно бит для данных. Необходимо " << dataSize
                << ", доступно " << (extractedBits.size() - pos) << std::endl;
            return "";
        }

        std::vector<bool> dataBits(extractedBits.begin() + pos,
            extractedBits.begin() + pos + dataSize);

        std::vector<uint8_t> compressedData = bitsToBytes(dataBits);
        std::string decompressedMessage = decompressData(compressedData);

        if (decompressedMessage.empty()) {
            std::cerr << "Ошибка при декомпрессии" << std::endl;
            return "";
        }

        std::cout << "Успешно извлечено сжатое сообщение с распределением по уровням: "
            << decompressedMessage.length() << " символов" << std::endl;

        return decompressedMessage;
    }

    // Внедрение сжатого сообщения со случайным распределением по уровням
    bool embedMessageRandomCompressedWithLevels(const std::string& message, uint32_t seed = 12345,
        int compressionLevel = Z_BEST_COMPRESSION) {
        if (!useLevels) {
            std::cerr << "Уровни не заданы" << std::endl;
            return false;
        }

        std::vector<uint8_t> compressedData = compressData(message, compressionLevel);
        if (compressedData.empty()) {
            std::cerr << "Ошибка при сжатии" << std::endl;
            return false;
        }

        std::vector<bool> messageBits = bytesToBits(compressedData);
        std::vector<bool> allBits;

        embedSizeHeader(allBits, static_cast<uint32_t>(messageBits.size()));
        allBits.insert(allBits.end(), messageBits.begin(), messageBits.end());

        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (!isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        if (availablePositions.empty()) {
            std::cerr << "Нет позиций для сжатия на указанных уровнях" << std::endl;
            return false;
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        size_t bitIndex = 0;
        size_t totalBits = allBits.size();

        if (availablePositions.size() < totalBits) {
            std::cerr << "Недостаточно позиций для сжатого сообщения! Доступно: "
                << availablePositions.size() << ", необходимо: " << totalBits << std::endl;
            return false;
        }

        for (size_t i = 0; i < permutation.size() && bitIndex < totalBits; i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            Point& vertex = triangles[triIdx].vertices[vertIdx];
            float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<uint8_t*>(&intCoord);
                bytes[0] = setLSB(bytes[0], allBits[bitIndex++]);
                *coordinate = intToFloat(intCoord);
            }
        }

        std::cout << "Успешно внедрено сжатое сообщение со случайным распределением по уровням модели: "
            << message.length() << " символов -> "
            << (compressedData.size() * 100.0 / message.length()) << "%)" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;
        std::cout << "Использовано " << bitIndex << " позиций из " << availablePositions.size()
            << " доступных на уровнях" << std::endl;
        return true;
    }

    // Извлечение сжатого сообщения со случайным распределением по уровням
    std::string extractMessageRandomCompressedWithLevels(uint32_t seed = 12345) {
        if (!useLevels) {
            std::cerr << "Уровни не заданы" << std::endl;
            return "";
        }

        std::vector<std::tuple<size_t, int, int>> availablePositions;

        for (size_t triIdx = 0; triIdx < triangles.size(); triIdx++) {
            if (!isTriangleInActiveLevel(triangles[triIdx])) {
                continue;
            }

            for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
                for (int coordIdx = 0; coordIdx < 3; coordIdx++) {
                    availablePositions.push_back(std::make_tuple(triIdx, vertIdx, coordIdx));
                }
            }
        }

        std::vector<size_t> permutation = generatePermutation(availablePositions.size(), seed);

        std::vector<bool> extractedBits;

        for (size_t i = 0; i < permutation.size(); i++) {
            size_t posIndex = permutation[i];
            const auto& position = availablePositions[posIndex];

            size_t triIdx = std::get<0>(position);
            int vertIdx = std::get<1>(position);
            int coordIdx = std::get<2>(position);

            const Point& vertex = triangles[triIdx].vertices[vertIdx];
            const float* coordinate = nullptr;

            switch (coordIdx) {
            case 0: coordinate = &vertex.x; break;
            case 1: coordinate = &vertex.y; break;
            case 2: coordinate = &vertex.z; break;
            }

            if (coordinate) {
                uint32_t intCoord = floatToInt(*coordinate);
                auto bytes = reinterpret_cast<const uint8_t*>(&intCoord);
                extractedBits.push_back(getLSB(bytes[0]));
            }
        }

        if (extractedBits.size() < 32) {
            std::cerr << "Не достаточно бит для заголовка" << std::endl;
            return "";
        }

        size_t pos = 0;
        uint32_t dataSize = extractSizeHeader(extractedBits, pos);

        if (extractedBits.size() < pos + dataSize) {
            std::cerr << "Недостаточно бит для данных. Необходимо " << dataSize
                << ", доступно " << (extractedBits.size() - pos) << std::endl;
            return "";
        }

        std::vector<bool> dataBits(extractedBits.begin() + pos,
            extractedBits.begin() + pos + dataSize);

        std::vector<uint8_t> compressedData = bitsToBytes(dataBits);
        std::string decompressedMessage = decompressData(compressedData);

        if (decompressedMessage.empty()) {
            std::cerr << "Ошибка при декомпрессии" << std::endl;
            return "";
        }

        std::cout << "Успешно извлечено сжатое сообщение со случайным распределением по уровням модели: "
            << decompressedMessage.length() << " символов" << std::endl;
        std::cout << "Зерно: " << seed << std::endl;

        return decompressedMessage;
    }
};

//int main() {
//    STLSteganography stl;
//    int choice;
//    uint32_t currentSeed = 12345;
//    int currentCompressionLevel = Z_BEST_COMPRESSION;
//    setlocale(LC_ALL, "RUS");
//
//    while (true) {
//        std::cout << "\nВыберите опцию:" << std::endl;
//        std::cout << "1. Встроить сообщение (обычный LSB)" << std::endl;
//        std::cout << "2. Извлечь сообщение (обычный LSB)" << std::endl;
//        std::cout << "3. Встроить сообщение с распределением по уровням" << std::endl;
//        std::cout << "4. Извлечь сообщение с распределением по уровням" << std::endl;
//        std::cout << "5. Задать зерно (текущее зерно: " << currentSeed << ")" << std::endl;
//        std::cout << "6. Встроить сообщение со случайным распределением" << std::endl;
//        std::cout << "7. Извлечь сообщение со случайным распределением" << std::endl;
//        std::cout << "8. Встроить сообщение со случайным распределением по уровням" << std::endl;
//        std::cout << "9. Извлечь сообщение со случайным распределением по уровням" << std::endl;
//        std::cout << "10. Встроить сообщение со сжатием (обычный LSB)" << std::endl;
//        std::cout << "11. Извлечь сообщение со сжатием (обычный LSB)" << std::endl;
//        std::cout << "12. Задать уровень сжатия (текущий уровень сжатия: " << currentCompressionLevel << ")" << std::endl;
//        std::cout << "13. Встроить сжатое сообщение со случайным распределением" << std::endl;
//        std::cout << "14. Извлечь сжатое сообщение со случайным распределением" << std::endl;
//        std::cout << "15. Встроить сжатое сообщение с распределением по уровням" << std::endl;
//        std::cout << "16. Извлечь сжатое сообщение с распределением по уровням" << std::endl;
//        std::cout << "17. Встроить сжатое сообщение со случайным распределением по уровням" << std::endl;
//        std::cout << "18. Извлечь сжатое сообщение со случайным распределением по уровням" << std::endl;
//        std::cout << "Введите выбор: ";
//
//        std::cin >> choice;
//        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
//
//        switch (choice) {
//        case 1: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            std::cout << "Enter message to embed: ";
//            std::getline(std::cin, message);
//            if (stl.readSTL(inputFile)) {
//                stl.printCapacity();
//                if (stl.embedMessage(message)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Message embedded successfully!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 2: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                std::string extractedMessage = stl.extractMessage();
//                std::cout << "Extracted message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 3: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            if (stl.readSTL(inputFile)) {
//                stl.analyzeZLevels();
//                int levels;
//                std::cout << "Enter number of levels: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter active levels mask:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                stl.printLevelCapacity();
//                std::cout << "Enter message to embed: ";
//                std::getline(std::cin, message);
//                if (stl.embedMessageWithLevels(message)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Message embedded successfully with level distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 4: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                int levels;
//                std::cout << "Enter number of levels used during embedding: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter the same levels mask used during embedding:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                std::string extractedMessage = stl.extractMessageWithLevels();
//                std::cout << "Extracted message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 5: {
//            std::cout << "Current seed: " << currentSeed << std::endl;
//            std::cout << "Enter new seed (0-4294967295): ";
//            std::cin >> currentSeed;
//            std::cin.ignore();
//            std::cout << "Seed set to: " << currentSeed << std::endl;
//            break;
//        }
//        case 6: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            std::cout << "Enter message to embed: ";
//            std::getline(std::cin, message);
//            if (stl.readSTL(inputFile)) {
//                stl.printCapacity();
//                if (stl.embedMessageRandom(message, false, currentSeed)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Message embedded successfully with random distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 7: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                std::string extractedMessage = stl.extractMessageRandom(false, currentSeed);
//                std::cout << "Extracted message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 8: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            if (stl.readSTL(inputFile)) {
//                stl.analyzeZLevels();
//                int levels;
//                std::cout << "Enter number of levels: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter active levels mask:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                stl.printLevelCapacity();
//                std::cout << "Enter message to embed: ";
//                std::getline(std::cin, message);
//                if (stl.embedMessageRandom(message, true, currentSeed)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Message embedded successfully with levels + random distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 9: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                int levels;
//                std::cout << "Enter number of levels used during embedding: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter the same levels mask used during embedding:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                std::string extractedMessage = stl.extractMessageRandom(true, currentSeed);
//                std::cout << "Extracted message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 10: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            std::cout << "Enter message to embed: ";
//            std::getline(std::cin, message);
//            if (stl.readSTL(inputFile)) {
//                stl.printCapacity();
//                if (stl.embedMessageCompressed(message, currentCompressionLevel)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Compressed message embedded successfully!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 11: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                std::string extractedMessage = stl.extractMessageCompressed();
//                std::cout << "Extracted compressed message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 12: {
//            std::cout << "Current compression level: " << currentCompressionLevel << std::endl;
//            std::cout << "Available levels:" << std::endl;
//            std::cout << "  " << Z_NO_COMPRESSION << " - No compression" << std::endl;
//            std::cout << "  " << Z_BEST_SPEED << " - Best speed" << std::endl;
//            std::cout << "  " << Z_BEST_COMPRESSION << " - Best compression" << std::endl;
//            std::cout << "  " << Z_DEFAULT_COMPRESSION << " - Default compression" << std::endl;
//            std::cout << "Enter new compression level: ";
//            std::cin >> currentCompressionLevel;
//            std::cin.ignore();
//            std::cout << "Compression level set to: " << currentCompressionLevel << std::endl;
//            break;
//        }
//        case 13: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            std::cout << "Enter message to embed: ";
//            std::getline(std::cin, message);
//            if (stl.readSTL(inputFile)) {
//                stl.printCapacity();
//                if (stl.embedMessageRandomCompressed(message, false, currentSeed, currentCompressionLevel)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Compressed message embedded successfully with random distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 14: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                std::string extractedMessage = stl.extractMessageRandomCompressed(false, currentSeed);
//                std::cout << "Extracted compressed message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 15: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            if (stl.readSTL(inputFile)) {
//                stl.analyzeZLevels();
//                int levels;
//                std::cout << "Enter number of levels: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter active levels mask:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                stl.printLevelCapacity();
//                std::cout << "Enter message to embed: ";
//                std::getline(std::cin, message);
//                if (stl.embedMessageCompressedWithLevels(message, currentCompressionLevel)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Compressed message embedded successfully with level distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 16: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                int levels;
//                std::cout << "Enter number of levels used during embedding: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter the same levels mask used during embedding:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                std::string extractedMessage = stl.extractMessageCompressedWithLevels();
//                std::cout << "Extracted compressed message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        case 17: {
//            std::string inputFile, outputFile, message;
//            std::cout << "Enter input STL filename: ";
//            std::getline(std::cin, inputFile);
//            std::cout << "Enter output STL filename: ";
//            std::getline(std::cin, outputFile);
//            if (stl.readSTL(inputFile)) {
//                stl.analyzeZLevels();
//                int levels;
//                std::cout << "Enter number of levels: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter active levels mask:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                stl.printLevelCapacity();
//                std::cout << "Enter message to embed: ";
//                std::getline(std::cin, message);
//                if (stl.embedMessageRandomCompressedWithLevels(message, currentSeed, currentCompressionLevel)) {
//                    stl.writeSTL(outputFile);
//                    std::cout << "Compressed message embedded successfully with random + level distribution!" << std::endl;
//                }
//            }
//            break;
//        }
//        case 18: {
//            std::string filename;
//            std::cout << "Enter STL filename: ";
//            std::getline(std::cin, filename);
//            if (stl.readSTL(filename)) {
//                int levels;
//                std::cout << "Enter number of levels used during embedding: ";
//                std::cin >> levels;
//                std::cin.ignore();
//                std::vector<bool> levelMask(levels, false);
//                std::cout << "Enter the same levels mask used during embedding:" << std::endl;
//                for (int i = 0; i < levels; i++) {
//                    char active;
//                    std::cout << "Level " << i << " active? (y/n): ";
//                    std::cin >> active;
//                    std::cin.ignore();
//                    levelMask[i] = (active == 'y' || active == 'Y');
//                }
//                stl.setLevelDistribution(levels, levelMask);
//                std::string extractedMessage = stl.extractMessageRandomCompressedWithLevels(currentSeed);
//                std::cout << "Extracted compressed message: " << extractedMessage << std::endl;
//            }
//            break;
//        }
//        default: {
//            return 0;
//        }
//        }
//
//        std::cout << "\nНажмите Enter, чтобы продолжить...";
//        std::cin.get();
//    }
//
//    return 0;
//}