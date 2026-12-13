#pragma once
#include "biblioteca/apresentavel.hpp"
#include "biblioteca/servico.hpp"
#include <QWidget>

class QLabel;
class QLineEdit;
class QListWidget;

namespace biblioteca {
class Janela final : public QWidget, public Apresentavel {
    Q_OBJECT
public:
    explicit Janela(QWidget* pai = nullptr);
    std::string texto() const override;

private slots:
    void cadastrar_livro();
    void buscar_livro();

private:
    void atualizar_lista();
    Servico servico_;
    QLineEdit* titulo_;
    QLineEdit* autor_;
    QLineEdit* ano_;
    QListWidget* lista_;
    QLabel* status_;
};
}
