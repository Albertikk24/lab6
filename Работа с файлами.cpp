/*********************************
 * Автор:     Иккерт А.С.        *
 * Название:  Работа с файлами   *
 * Вариант:   7                  *
 *********************************/



#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Структура для хранения информации об ученике
struct Student {
    string surname;
    string name;
    string className;
    int historyGrade;
    int mathGrade;
    int physicsGrade;
    double averageGrade;
};

// Функция для чтения данных из файла
vector<Student> readStudentsFromFile(const string& filename) {
    vector<Student> students;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "Ошибка открытия файла!" << endl;
        return students;
    }
    
    Student student;
    while (file >> student.surname >> student.name >> student.className 
                >> student.historyGrade >> student.mathGrade >> student.physicsGrade) {
        // Вычисляем средний балл
        student.averageGrade = (student.historyGrade + student.mathGrade + student.physicsGrade) / 3.0;
        students.push_back(student);
    }
    
    file.close();
    return students;
}

// Функция для вывода информации об учениках заданного класса
void printStudentsByClass(const vector<Student>& students, const string& targetClass) {
    cout << "\n=== Ученики класса " << targetClass << " ===\n";
    cout << setw(15) << left << "Фамилия" 
         << setw(15) << "Имя" 
         << setw(8) << "История" 
         << setw(10) << "Математика" 
         << setw(8) << "Физика" 
         << setw(10) << "Средний" << endl;
    cout << string(66, '-') << endl;
    
    double classTotalAverage = 0;
    int count = 0;
    
    for (const auto& student : students) {
        if (student.className == targetClass) {
            cout << setw(15) << left << student.surname
                 << setw(15) << student.name
                 << setw(8) << student.historyGrade
                 << setw(10) << student.mathGrade
                 << setw(8) << student.physicsGrade
                 << setw(10) << fixed << setprecision(2) << student.averageGrade << endl;
            
            classTotalAverage += student.averageGrade;
            count++;
        }
    }
    
    if (count > 0) {
        cout << string(66, '-') << endl;
        cout << "Средний балл по классу: " << fixed << setprecision(2) 
             << (classTotalAverage / count) << endl;
    } else {
        cout << "Ученики класса " << targetClass << " не найдены." << endl;
    }
}

// Функция для поиска самого неуспевающего ученика
void findWorstStudent(const vector<Student>& students) {
    if (students.empty()) {
        cout << "Нет данных об учениках." << endl;
        return;
    }
    
    double minAverage = numeric_limits<double>::max();
    vector<Student> worstStudents;
    
    // Находим минимальный средний балл
    for (const auto& student : students) {
        if (student.averageGrade < minAverage) {
            minAverage = student.averageGrade;
        }
    }
    
    // Собираем всех учеников с минимальным средним баллом
    for (const auto& student : students) {
        if (student.averageGrade == minAverage) {
            worstStudents.push_back(student);
        }
    }
    
    // Выводим результат
    cout << "\n=== Самый неуспевающий ученик(и) ===\n";
    cout << "Минимальный средний балл: " << fixed << setprecision(2) << minAverage << endl;
    cout << setw(15) << left << "Фамилия" 
         << setw(15) << "Имя" 
         << setw(8) << "Класс" 
         << setw(8) << "История" 
         << setw(10) << "Математика" 
         << setw(8) << "Физика" << endl;
    cout << string(64, '-') << endl;
    
    for (const auto& student : worstStudents) {
        cout << setw(15) << left << student.surname
             << setw(15) << student.name
             << setw(8) << student.className
             << setw(8) << student.historyGrade
             << setw(10) << student.mathGrade
             << setw(8) << student.physicsGrade << endl;
    }
}

int main() {
    string filename;
    cout << "Введите имя файла с данными: ";
    cin >> filename;
    
    // Чтение данных из файла
    vector<Student> students = readStudentsFromFile(filename);
    
    if (students.empty()) {
        cout << "Не удалось прочитать данные из файла." << endl;
        return 1;
    }
    
    cout << "Успешно загружено " << students.size() << " записей об учениках." << endl;
    
    // Запрос класса для отображения
    string targetClass;
    cout << "\nВведите класс для отображения (например, 10A): ";
    cin >> targetClass;
    
    // Вывод учеников заданного класса
    printStudentsByClass(students, targetClass);
    
    // Поиск и вывод самого неуспевающего ученика
    findWorstStudent(students);
    
    return 0;
}