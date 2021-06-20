#include "MainWindow.h"

#include "invoice/sample_data.hpp"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    invoice::InMemoryRepository repository;
    invoice::sample::load_into(repository);
    invoice::InvoiceService service{repository};

    MainWindow window{service};
    window.show();

    return app.exec();
}

