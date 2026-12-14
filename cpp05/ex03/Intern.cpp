#include "Intern.hpp"

Intern::Intern() {
}

// an Intern has no attributes, so there is nothing to copy
Intern::Intern(const Intern& other) {
    (void)other;
}

Intern& Intern::operator=(const Intern& other) {
    (void)other;
    return *this;
}

Intern::~Intern() {
}

AForm* Intern::createPresident(const std::string& target) const {
    return new PresidentialPardonForm(target);
}

AForm* Intern::createRobotomy(const std::string& target) const {
    return new RobotomyRequestForm(target);
}

AForm* Intern::createShrubbery(const std::string& target) const {
    return new ShrubberyCreationForm(target);
}

// names[i] goes with funcPointers[i], so we just loop over the names
// instead of writing a big if / else if / else
AForm* Intern::makeForm(const std::string& name, const std::string& target) {
    static const std::string names[3] = {
        "presidential pardon",
        "robotomy request",
        "shrubbery creation"
    };

    static const FormPointer funcPointers[3] = {
        &Intern::createPresident,
        &Intern::createRobotomy,
        &Intern::createShrubbery
    };

    for (size_t i = 0; i < 3; i++) {
        if (name == names[i]) {
            std::cout << "Intern creates " << name << std::endl;
            return (this->*funcPointers[i])(target);
        }
    }

    std::cout << "Intern can't create \"" << name << "\": this form does not exist" << std::endl;
    return NULL;
}
