#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

void printVector(const char* name, const glm::vec4& value) {
    std::cout << name << ": " << value.x << ", " << value.y << ", " 
              << value.z << ", " << value.w << "\n";
}

int main() {
    const glm::vec3 vector{3.0f, 4.0f, 0.0f};
    const glm::vec3 unit = glm::normalize(vector);
    
    std::cout << "Length: " << glm::length(vector) << "\n";
    std::cout << "Unit: " << unit.x << ", " << unit.y << ", " << unit.z << "\n";

    const glm::mat4 identity{1.0f};

    const glm::mat4 translation = glm::translate(identity, 
                                                 glm::vec3(2.0f, 0.0f, 0.0f));
    const glm::mat4 rotation = glm::rotate(identity, glm::radians(90.0f), 
                                           glm::vec3(0.0f, 0.0f, 1.0f));
    const glm::vec4 point{1.0f, 0.0f, 0.0f, 1.0f};
    const glm::vec4 direction{1.0f, 0.0f, 0.0f, 0.0f};

    printVector("T * point", translation * point);
    printVector("R * direction", rotation * direction);
    printVector("T * R * point", translation * rotation * point);
    printVector("R * T * point", rotation * translation * point);
}