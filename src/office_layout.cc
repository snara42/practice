#include "office_layout.hpp"

#include <stdexcept>

/* Constructor
   Initializes the office layout with the given number of rows and columns.
   All desks are initially empty. Staff array starts with capacity 4. */
OfficeLayout::OfficeLayout(unsigned int desk_rows,
                           const std::string& office_name,
                           unsigned int desk_cols):
    desk_rows_(desk_rows),
    desk_cols_(desk_cols),
    names_size_(0),
    names_capacity_(4),
    office_name_(office_name) {
  desks_ = new unsigned int*[desk_rows_];
  for (unsigned int i = 0; i < desk_rows_; i++) {
    desks_[i] = new unsigned int[desk_cols_];
    for (unsigned int j = 0; j < desk_cols_; j++) {
      desks_[i][j] = kEmptyDesk;
    }
  }
  staff_names_ = new std::string[names_capacity_];
}

/* AddStaffMember
   Adds a staff member, resizes staff array if needed.
   Uses index in the array as the staff ID.
   Returns new staff ID. */
// TODO: Implement
unsigned int OfficeLayout::AddStaffMember(const std::string& staff_name) {
  (void)staff_name;  // remove me
  return 0;
}

/* Copy constructor */
// TODO: Implement
OfficeLayout::OfficeLayout(const OfficeLayout& rhs) = default;

/* Copy assignment operator */
// TODO: Implement
OfficeLayout& OfficeLayout::operator=(const OfficeLayout& rhs) = default;

/* Destructor */
// TODO: Implement
OfficeLayout::~OfficeLayout() = default;

/* GetNumDeskRows
   Returns number of desk rows. */
unsigned int OfficeLayout::GetNumDeskRows() const { return desk_rows_; }

/* GetNumDeskCols
   Returns number of desk columns. */
unsigned int OfficeLayout::GetNumDeskCols() const { return desk_cols_; }

/* GetStaffMemberById
   Returns staff name for a given ID.
   Throws std::invalid_argument if ID is invalid. */
std::string OfficeLayout::GetStaffMemberById(unsigned int id) const {
  if (id >= names_size_) throw std::invalid_argument("invalid id");
  return staff_names_[id];
}

/* GetStaffMemberByDeskPosition
   Returns staff name at given desk coordinates.
   Returns "EMPTY" if desk is empty.
   Throws std::invalid_argument if row/col are out of bounds. */
std::string OfficeLayout::GetStaffMemberByDeskPosition(unsigned int row,
                                                       unsigned int col) const {
  if (row >= desk_rows_ || col >= desk_cols_)
    throw std::invalid_argument("out of bounds");

  unsigned int id = desks_[row][col];
  return (id == kEmptyDesk) ? "EMPTY" : GetStaffMemberById(id);
}

/* RemoveStaffMember
   Vacates all desks for the staff member and shifts remaining staff IDs.
   Throws std::invalid_argument if staff ID is invalid. */
void OfficeLayout::RemoveStaffMember(unsigned int staff_id) {
  if (staff_id >= names_size_) throw std::invalid_argument("invalid id");

  for (unsigned int i = 0; i < desk_rows_; i++)
    for (unsigned int j = 0; j < desk_cols_; j++)
      if (desks_[i][j] == staff_id) desks_[i][j] = kEmptyDesk;

  for (unsigned int i = staff_id; i + 1 < names_size_; i++)
    staff_names_[i] = staff_names_[i + 1];
  names_size_--;

  for (unsigned int i = 0; i < desk_rows_; i++)
    for (unsigned int j = 0; j < desk_cols_; j++)
      if (desks_[i][j] != kEmptyDesk && desks_[i][j] > staff_id) desks_[i][j]--;
}

/* AssignStaffToDesks
   Assigns all staff to desks in row-major order.
   Throws std::runtime_error if there are more staff than desks. */
void OfficeLayout::AssignStaffToDesks() {
  unsigned int total = desk_rows_ * desk_cols_;
  if (names_size_ > total) throw std::runtime_error("not enough desks");

  for (unsigned int i = 0; i < desk_rows_; i++)
    for (unsigned int j = 0; j < desk_cols_; j++) desks_[i][j] = kEmptyDesk;

  unsigned int id = 0;
  for (unsigned int i = 0; i < desk_rows_ && id < names_size_; i++)
    for (unsigned int j = 0; j < desk_cols_ && id < names_size_; j++)
      desks_[i][j] = id++;
}

/* ResizeOffice (optional challenge)
   Resizes office dimensions and preserves existing desk assignments.
   Throws std::runtime_error if there are more staff than new desks. */
void OfficeLayout::ResizeOffice(unsigned int new_rows,
                                const std::string& new_name,
                                unsigned int new_cols) {
  // implement yourself for an optional challenge
  /*
  unsigned int total = new_rows * new_cols;
  if (names_size_ > total) throw std::runtime_error("not enough desks");

  auto* new_desks = new unsigned int*[new_rows];
  for (unsigned int i = 0; i < new_rows; i++) {
    new_desks[i] = new unsigned int[new_cols];
    for (unsigned int j = 0; j < new_cols; j++) new_desks[i][j] = kEmptyDesk;
  }

  for (unsigned int i = 0; i < desk_rows_ && i < new_rows; i++)
    for (unsigned int j = 0; j < desk_cols_ && j < new_cols; j++)
      new_desks[i][j] = desks_[i][j];

  for (unsigned int i = 0; i < desk_rows_; i++) delete[] desks_[i];
  delete[] desks_;

  desks_ = new_desks;
  desk_rows_ = new_rows;
  desk_cols_ = new_cols;
  office_name_ = new_name;
  */
}