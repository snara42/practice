#ifndef OFFICE_LAYOUT_HPP
#define OFFICE_LAYOUT_HPP

#include <limits>
#include <string>

static const unsigned int kEmptyDesk = std::numeric_limits<unsigned int>::max();

class OfficeLayout {
public:
  OfficeLayout(unsigned int desk_rows,
               const std::string& office_name,
               unsigned int desk_cols);

  OfficeLayout(const OfficeLayout& rhs);

  OfficeLayout& operator=(const OfficeLayout& rhs);

  unsigned int GetNumDeskRows() const;

  unsigned int GetNumDeskCols() const;

  std::string GetStaffMemberById(unsigned int id) const;

  std::string GetStaffMemberByDeskPosition(unsigned int row,
                                           unsigned int col) const;

  unsigned int AddStaffMember(const std::string& staff_name);

  void RemoveStaffMember(unsigned int staff_id);

  void AssignStaffToDesks();

  void ResizeOffice(unsigned int new_rows,
                    const std::string& new_name,
                    unsigned int new_cols);

  ~OfficeLayout();

private:
  unsigned int desk_rows_;
  unsigned int desk_cols_;
  unsigned int** desks_;

  std::string* staff_names_;
  unsigned int names_size_;
  unsigned int names_capacity_;

  std::string office_name_;
};

#endif  // OFFICE_LAYOUT_HPP
