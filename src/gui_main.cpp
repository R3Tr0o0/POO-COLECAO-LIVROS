#include "biblioteca/janela.hpp"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    biblioteca::Janela janela;
    janela.show();
    return app.exec();
}
