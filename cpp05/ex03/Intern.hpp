#pragma once

# include "AForm.hpp"
# include "PresidentialPardonForm.hpp"
# include "RobotomyRequestForm.hpp"
# include "ShrubberyCreationForm.hpp"
# include <iostream>

class Intern {
    private:
        // a "pointer to a member function" of Intern that takes a target
        // and returns a new form
        typedef AForm *(Intern::*FormPointer)(const std::string& target) const;
        AForm* createPresident(const std::string& target) const;
        AForm* createRobotomy(const std::string& target) const;
        AForm* createShrubbery(const std::string& target) const;
    public:
        Intern();
        Intern(const Intern& other);
        Intern& operator=(const Intern& other);
        ~Intern();
        AForm* makeForm(const std::string& name, const std::string& target);
};
