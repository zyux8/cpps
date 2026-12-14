#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    // so the robotomy is really 50% success / 50% failure
    std::srand(std::time(NULL));

    Bureaucrat boss("Boss", 1);
    Bureaucrat clerk("Clerk", 150);
    Bureaucrat gardener("Gardener", 137);
    Bureaucrat robotExec("RobotExec", 45);

    ShrubberyCreationForm shrub("garden");
    RobotomyRequestForm robot("Bender");
    PresidentialPardonForm pardon("Zoidberg");

    std::cout << "=== Unsigned forms cannot execute ===" << std::endl;
    boss.executeForm(shrub);
    boss.executeForm(robot);
    boss.executeForm(pardon);

    std::cout << "\n=== Grade too low to sign ===" << std::endl;
    clerk.signForm(shrub);
    clerk.signForm(robot);
    clerk.signForm(pardon);

    std::cout << "\n=== Sign the forms ===" << std::endl;
    boss.signForm(shrub);
    boss.signForm(robot);
    boss.signForm(pardon);
    std::cout << shrub << std::endl;
    std::cout << robot << std::endl;
    std::cout << pardon << std::endl;

    std::cout << "\n=== Grade too low to execute ===" << std::endl;
    clerk.executeForm(shrub);
    gardener.executeForm(robot);
    robotExec.executeForm(pardon);

    std::cout << "\n=== Valid execution ===" << std::endl;
    gardener.executeForm(shrub);  // creates the file garden_shrubbery
    robotExec.executeForm(robot);
    robotExec.executeForm(robot); // again, to see the 50%
    robotExec.executeForm(robot);
    boss.executeForm(pardon);

    return 0;
}
