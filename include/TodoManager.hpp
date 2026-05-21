#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/TodoItem.hpp"

class TodoManager {
public:
  TodoManager();

  const std::vector<std::unique_ptr<TodoItem>> &getPendingTasks() const;
  const std::vector<std::unique_ptr<TodoItem>> &getCompletedTasks() const;
  const std::vector<std::string> &getCategories() const;

  void addTask(const std::string &title, const std::string &desc,
               const std::string &category);
  void addCategory(const std::string &category_name);
  void deletePendingTask(size_t index);
  void deleteCompletedTask(size_t index);
  void saveToFile(const std::string &filename = "todo_storage.txt");
  void loadFromFile(const std::string &filename = "todo_storage.txt");
  void completeTask(size_t index);

private:
  std::vector<std::unique_ptr<TodoItem>> pending_tasks;
  std::vector<std::unique_ptr<TodoItem>> completed_tasks;
  std::vector<std::string> categories;
};