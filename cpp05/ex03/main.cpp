#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(NULL));

    Intern someRandomIntern;
    Bureaucrat boss("Boss", 1);

    std::cout << "=== The intern makes the forms ===" << std::endl;
    AForm* shrub = someRandomIntern.makeForm("shrubbery creation", "home");
    AForm* robot = someRandomIntern.makeForm("robotomy request", "Bender");
    AForm* pardon = someRandomIntern.makeForm("presidential pardon", "Arthur Dent");
    AForm* wrong = someRandomIntern.makeForm("coffee request", "Boss");

    if (wrong == NULL)
        std::cout << "wrong is NULL" << std::endl;

    std::cout << "\n=== The boss signs and executes them ===" << std::endl;
    if (shrub != NULL) {
        std::cout << *shrub << std::endl;
        boss.signForm(*shrub);
        boss.executeForm(*shrub); // creates the file home_shrubbery
    }
    if (robot != NULL) {
        std::cout << *robot << std::endl;
        boss.signForm(*robot);
        boss.executeForm(*robot);
    }
    if (pardon != NULL) {
        std::cout << *pardon << std::endl;
        boss.signForm(*pardon);
        boss.executeForm(*pardon);
    }

    // makeForm used new, so we have to delete
    delete shrub;
    delete robot;
    delete pardon;
    return 0;
}
