#include <iostream>

#include "office_layout.hpp"

// Helper function to print out the current office layout
void PrintOfficeLayout(const OfficeLayout& office) {
  std::cout << "Office Layout:\n";
  for (unsigned int i = 0; i < office.GetNumDeskRows(); i++) {
    for (unsigned int j = 0; j < office.GetNumDeskCols(); j++) {
      std::cout << office.GetStaffMemberByDeskPosition(i, j) << " ";
    }
    std::cout << "\n";
  }
}

int main() {
  OfficeLayout office(2, "Siebel 2406", 3);

  office.AddStaffMember("Alice");
  unsigned int bob = office.AddStaffMember("Bob");
  office.AddStaffMember("Charlie");

  office.AssignStaffToDesks();
  std::cout << "Initial layout:\n";
  PrintOfficeLayout(office);

  office.RemoveStaffMember(bob);
  office.AssignStaffToDesks();

  std::cout << "\nAfter removing Bob:\n";
  PrintOfficeLayout(office);

  OfficeLayout copy = office;
  copy.AddStaffMember("Diana");

  std::cout << "\nOriginal first employee: " << office.GetStaffMemberById(0)
            << "\n";
  std::cout << "Copy new employee: " << copy.GetStaffMemberById(2) << "\n";

  OfficeLayout assigned(1, "Temp", 1);
  assigned = office;

  std::cout << "\nAssigned layout:\n";
  PrintOfficeLayout(assigned);

  office.ResizeOffice(3, "New Office", 3);
  office.AssignStaffToDesks();

  std::cout << "\nResized layout:\n";
  PrintOfficeLayout(office);

  return 0;
}