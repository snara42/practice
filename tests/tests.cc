// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <stdexcept>

#include "office_layout.hpp"

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

TEST_CASE("Add staff members and get by ID", "[AddStaffMember]") {
  OfficeLayout office(2, "Main", 2);
  unsigned int alice_id = office.AddStaffMember("Alice");
  unsigned int bob_id = office.AddStaffMember("Bob");

  REQUIRE(office.GetStaffMemberById(alice_id) == "Alice");
  REQUIRE(office.GetStaffMemberById(bob_id) == "Bob");
}

TEST_CASE("Get staff by desk position and assign desks", "[AddStaffMember]") {
  OfficeLayout office(2, "Main", 2);
  office.AddStaffMember("Alice");    // ID 0
  office.AddStaffMember("Bob");      // ID 1
  office.AddStaffMember("Charlie");  // ID 2

  office.AssignStaffToDesks();

  REQUIRE(office.GetStaffMemberByDeskPosition(0, 0) == "Alice");
  REQUIRE(office.GetStaffMemberByDeskPosition(0, 1) == "Bob");
  REQUIRE(office.GetStaffMemberByDeskPosition(1, 0) == "Charlie");
  REQUIRE(office.GetStaffMemberByDeskPosition(1, 1) == "EMPTY");

  // Out-of-bounds check
  REQUIRE_THROWS_AS(office.GetStaffMemberByDeskPosition(2, 0),
                    std::invalid_argument);
  REQUIRE_THROWS_AS(office.GetStaffMemberByDeskPosition(0, 2),
                    std::invalid_argument);
}

TEST_CASE("Remove staff member updates desks and IDs", "[AddStaffMember]") {
  OfficeLayout office(2, "Main", 2);
  office.AddStaffMember("Alice");    // 0
  office.AddStaffMember("Bob");      // 1
  office.AddStaffMember("Charlie");  // 2
  office.AssignStaffToDesks();

  office.RemoveStaffMember(1);  // Remove Bob
  office.AssignStaffToDesks();

  REQUIRE(office.GetStaffMemberByDeskPosition(0, 0) == "Alice");
  REQUIRE(office.GetStaffMemberByDeskPosition(0, 1) == "Charlie");
}

TEST_CASE("Copy constructor creates deep copy", "[Copy Constructor]") {
  OfficeLayout office1(2, "Original", 2);
  office1.AddStaffMember("Alice");
  office1.AddStaffMember("Bob");
  office1.AssignStaffToDesks();

  OfficeLayout copy = office1;
  copy.RemoveStaffMember(0);  // remove Alice from copy

  REQUIRE(office1.GetStaffMemberById(0) == "Alice");  // original unaffected
  REQUIRE(copy.GetStaffMemberById(0) == "Bob");       // copy updated
}

TEST_CASE("Assignment operator creates deep copy", "[Copy Assignment]") {
  OfficeLayout office1(2, "Original", 2);
  office1.AddStaffMember("Alice");
  office1.AddStaffMember("Bob");
  office1.AssignStaffToDesks();

  OfficeLayout assigned(1, "Temp", 1);
  assigned = office1;
  assigned.RemoveStaffMember(1);  // remove Bob from copy

  REQUIRE(office1.GetStaffMemberById(1) == "Bob");  // original unaffected
}

TEST_CASE("Assignment operator works with self assignment",
          "[Copy Assignment]") {
  OfficeLayout office1(2, "Original", 2);
  office1.AddStaffMember("Alice");
  office1.AddStaffMember("Bob");
  office1.AssignStaffToDesks();

  OfficeLayout* office2 = &office1;

  *office2 = office1;            // should do nothing
  office1.RemoveStaffMember(0);  // remove Alice

  REQUIRE(
      office1.GetStaffMemberById(0) ==
      "Bob");  // should work, may cause errors if self assignment not handled
}

TEST_CASE("Staff array resizes correctly", "[ResizeOffice]") {
  OfficeLayout office(1, "ResizeTest", 1);

  const int kStaffToAdd = 10;

  for (int i = 0; i < kStaffToAdd; ++i) {
    office.AddStaffMember("Staff" + std::to_string(i));
  }

  for (int i = 0; i < kStaffToAdd; ++i) {
    REQUIRE(office.GetStaffMemberById(i) == "Staff" + std::to_string(i));
  }
}

TEST_CASE("Resize office preserves desks", "[ResizeOffice]") {
  OfficeLayout office(2, "Main", 2);
  office.AddStaffMember("Alice");
  office.AddStaffMember("Bob");
  office.AssignStaffToDesks();

  office.ResizeOffice(3, "NewOffice", 3);
  office.AssignStaffToDesks();

  REQUIRE(office.GetNumDeskRows() == 3);
  REQUIRE(office.GetNumDeskCols() == 3);
  REQUIRE(office.GetStaffMemberByDeskPosition(0, 0) == "Alice");
  REQUIRE(office.GetStaffMemberByDeskPosition(0, 1) == "Bob");
}

TEST_CASE("Destructor runs without crashing (verify memory with Valgrind/ASan)",
          "[Destructor]") {
  {
    OfficeLayout temp(2, "TempOffice", 2);
    temp.AddStaffMember("Alice");
    temp.AddStaffMember("Bob");
    temp.AssignStaffToDesks();
  }
  SUCCEED("Destructor ran without crashing. Are there no ASAN leaks detected?");
}

/////////////////////////////////////////////////////////////////////////////////////////////