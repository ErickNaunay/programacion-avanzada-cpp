
// Proyecto Final


#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Vector2D {
    int x{0};
    int y{0};
    Vector2D operator+(const Vector2D& otro) const { return {x + otro.x, y + otro.y}; }
    bool operator==(const Vector2D& otro) const { return x == otro.x && y == otro.y; }
};
inline std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    return os << '(' << v.x << ", " << v.y << ')';
}

template <typename T>
class Grilla {
public:
    Grilla(int ancho, int alto, const T& inicial = T{})
        : ancho_(ancho), alto_(alto), datos_(nullptr) {
        if (ancho <= 0 || alto <= 0) throw std::invalid_argument("dimensiones invalidas");
        const auto cantidad = static_cast<std::size_t>(ancho_) * static_cast<std::size_t>(alto_);
        std::unique_ptr<T[]> temporal(new T[cantidad]);
        std::fill_n(temporal.get(), cantidad, inicial);
        datos_ = temporal.release();
    }
    ~Grilla() { delete[] datos_; }
    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;
    Grilla(Grilla&& otra) noexcept
        : ancho_(std::exchange(otra.ancho_, 0)), alto_(std::exchange(otra.alto_, 0)), datos_(std::exchange(otra.datos_, nullptr)) {}
    Grilla& operator=(Grilla&& otra) noexcept {
        if (this != &otra) {
            delete[] datos_;
            ancho_ = std::exchange(otra.ancho_, 0);
            alto_ = std::exchange(otra.alto_, 0);
            datos_ = std::exchange(otra.datos_, nullptr);
        }
        return *this;
    }
    T& at(int x, int y) {
        validar(x, y);
        return datos_[static_cast<std::size_t>(y) * static_cast<std::size_t>(ancho_) + static_cast<std::size_t>(x)];
    }
    const T& at(int x, int y) const {
        validar(x, y);
        return datos_[static_cast<std::size_t>(y) * static_cast<std::size_t>(ancho_) + static_cast<std::size_t>(x)];
    }
    int ancho() const noexcept { return ancho_; }
    int alto() const noexcept { return alto_; }
    bool vacia() const noexcept { return datos_ == nullptr; }
private:
    void validar(int x, int y) const {
        if (!datos_ || x < 0 || y < 0 || x >= ancho_ || y >= alto_) throw std::out_of_range("celda fuera de la grilla");
    }
    int ancho_{0};
    int alto_{0};
    T* datos_{nullptr};
};

class Dibujable {
public:
    virtual ~Dibujable() = default;
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};
class Colisionable {
public:
    virtual ~Colisionable() = default;
    virtual Vector2D posicion() const = 0;
    virtual void recibirImpacto(int dano = 1) = 0;
};
class Entidad : public Dibujable, public Colisionable {
public:
    explicit Entidad(Vector2D p) : posicion_(p) {}
    ~Entidad() override = default;
    Vector2D posicion() const override { return posicion_; }
    void fijarPosicion(Vector2D p) { posicion_ = p; }
    virtual void actualizar(int cuadro) = 0;
protected:
    Vector2D posicion_;
};

class Arma {
public:
    explicit Arma(int cadencia = 5) { fijarCadencia(cadencia); }
    void fijarCadencia(int cadencia) {
        if (cadencia < 1) throw std::invalid_argument("cadencia invalida");
        cadencia_ = cadencia;
    }
    int cadencia() const noexcept { return cadencia_; }
    bool puedeDisparar(int cuadroActual, int ultimoDisparo) const noexcept {
        return ultimoDisparo < 0 || cuadroActual - ultimoDisparo >= cadencia_;
    }
private:
    int cadencia_{5};
};

class NaveJugador final : public Entidad {
public:
    NaveJugador() : Entidad({30, 19}) {}
    void mover(int dx) { posicion_.x = std::clamp(posicion_.x + dx, 0, 59); }
    bool disparar(int cuadro) {
        if (!arma_.puedeDisparar(cuadro, ultimoDisparo_)) return false;
        ultimoDisparo_ = cuadro;
        return true;
    }
    int vidas() const noexcept { return vidas_; }
    void recibirImpacto(int dano = 1) override { vidas_ = std::max(0, vidas_ - std::max(0, dano)); }
    void dibujar(Grilla<char>& pantalla) const override { pantalla.at(posicion_.x, posicion_.y) = 'A'; }
    void actualizar(int) override {}
    void reiniciar() { posicion_ = {30, 19}; vidas_ = 3; ultimoDisparo_ = -1; }
private:
    Arma arma_;
    int vidas_{3};
    int ultimoDisparo_{-1};
};

class Proyectil final : public Entidad {
public:
    Proyectil(Vector2D p, bool delJugador) : Entidad(p), delJugador_(delJugador) {}
    bool esDelJugador() const noexcept { return delJugador_; }
    bool activo() const noexcept { return activo_; }
    void recibirImpacto(int = 1) override { activo_ = false; }
    void actualizar(int) override { posicion_.y += delJugador_ ? -1 : 1; }
    void dibujar(Grilla<char>& pantalla) const override {
        if (posicion_.x >= 0 && posicion_.x < 60 && posicion_.y >= 0 && posicion_.y < 20)
            pantalla.at(posicion_.x, posicion_.y) = delJugador_ ? '|' : '!';
    }
private:
    bool delJugador_;
    bool activo_{true};
};

class Enemigo : public Entidad {
public:
    Enemigo(Vector2D p, int vidas) : Entidad(p), vidas_(vidas) {}
    ~Enemigo() override = default;
    void recibirImpacto(int dano = 1) override { vidas_ = std::max(0, vidas_ - std::max(0, dano)); }
    bool destruido() const noexcept { return vidas_ <= 0; }
    virtual int puntos() const noexcept = 0;
    virtual std::optional<Vector2D> disparar(int cuadro) const = 0;
protected:
    int vidas_;
};

class EnemigoRaso final : public Enemigo {
public:
    explicit EnemigoRaso(Vector2D p) : Enemigo(p, 1) {}
    void actualizar(int cuadro) override {
        if (cuadro % 10 != 0) return;
        const int siguiente = posicion_.x + direccion_;
        if (siguiente < 0 || siguiente >= 60) { posicion_.y++; direccion_ *= -1; }
        else posicion_.x = siguiente;
    }
    int puntos() const noexcept override { return 10; }
    std::optional<Vector2D> disparar(int cuadro) const override {
        if ((cuadro + columnaInicial_) % 60 == 0) return Vector2D{posicion_.x, posicion_.y + 1};
        return std::nullopt;
    }
    void establecerColumnaInicial(int x) { columnaInicial_ = x; }
    void dibujar(Grilla<char>& p) const override { if (enCampo()) p.at(posicion_.x, posicion_.y) = 'W'; }
private:
    bool enCampo() const { return posicion_.x >= 0 && posicion_.x < 60 && posicion_.y >= 0 && posicion_.y < 20; }
    int direccion_{1};
    int columnaInicial_{0};
};
class EnemigoZigzag final : public Enemigo {
public:
    explicit EnemigoZigzag(Vector2D p) : Enemigo(p, 1) {}
    void actualizar(int cuadro) override {
        if (cuadro % 5 != 0) return;
        const int siguiente = posicion_.x + direccion_;
        if (siguiente < 0 || siguiente >= 60) { direccion_ *= -1; avances_ = 0; return; }
        posicion_.x = siguiente;
        ++avances_;
        if (avances_ == 4) { direccion_ *= -1; posicion_.y++; avances_ = 0; }
    }
    int puntos() const noexcept override { return 20; }
    std::optional<Vector2D> disparar(int) const override { return std::nullopt; }
    void dibujar(Grilla<char>& p) const override { if (posicion_.x >= 0 && posicion_.x < 60 && posicion_.y >= 0 && posicion_.y < 20) p.at(posicion_.x, posicion_.y) = 'M'; }
private:
    int direccion_{1};
    int avances_{0};
};
class Nodriza final : public Enemigo {
public:
    explicit Nodriza(Vector2D p) : Enemigo(p, 3) {}
    void actualizar(int cuadro) override {
        if (cuadro % 3 != 0) return;
        const int siguiente = posicion_.x + direccion_;
        if (siguiente < 0 || siguiente >= 60) direccion_ *= -1;
        posicion_.x += direccion_;
    }
    int puntos() const noexcept override { return 100; }
    std::optional<Vector2D> disparar(int cuadro) const override {
        if (cuadro % 15 == 0) return Vector2D{posicion_.x, posicion_.y + 1};
        return std::nullopt;
    }
    void dibujar(Grilla<char>& p) const override {
        if (posicion_.x >= 0 && posicion_.x < 60 && posicion_.y >= 0 && posicion_.y < 20)
            p.at(posicion_.x, posicion_.y) = vidas_ == 3 ? 'N' : 'n';
    }
private:
    int direccion_{1};
};
// Extensión: Cazador (C). Avanza una columna cada 4 cuadros y vale 30 puntos.
class EnemigoCazador final : public Enemigo {
public:
    explicit EnemigoCazador(Vector2D p) : Enemigo(p, 2) {}
    void actualizar(int cuadro) override {
        if (cuadro % 4 == 0) {
            const int siguiente = posicion_.x + direccion_;
            if (siguiente < 0 || siguiente >= 60) direccion_ *= -1;
            posicion_.x += direccion_;
        }
    }
    int puntos() const noexcept override { return 30; }
    std::optional<Vector2D> disparar(int cuadro) const override {
        if (cuadro % 20 == 0) return Vector2D{posicion_.x, posicion_.y + 1};
        return std::nullopt;
    }
    void dibujar(Grilla<char>& p) const override { if (posicion_.x >= 0 && posicion_.x < 60 && posicion_.y >= 0 && posicion_.y < 20) p.at(posicion_.x, posicion_.y) = 'C'; }
private:
    int direccion_{1};
};

class Nivel {
public:
    explicit Nivel(std::vector<std::string> filas) : filas_(std::move(filas)) {
        if (filas_.empty() || filas_.size() > 18) throw std::invalid_argument("cantidad de filas invalida");
        for (const auto& fila : filas_) {
            if (fila.size() != 60) throw std::invalid_argument("fila de largo distinto a 60");
            for (char c : fila) if (c != ' ' && c != '#' && c != 'W' && c != 'M' && c != 'N' && c != 'C')
                throw std::invalid_argument("caracter desconocido en el nivel");
        }
    }
    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;
    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;
    const std::vector<std::string>& filas() const noexcept { return filas_; }
private:
    std::vector<std::string> filas_;
};

class Marcador {
public:
    void sumar(int puntos) {
        if (puntos < 0) throw std::invalid_argument("puntaje negativo");
        puntaje_ += puntos;
    }
    int puntaje() const noexcept { return puntaje_; }
    void terminarPartida() { terminados_.push_back(puntaje_); }
    std::optional<int> mejorPuntaje() const {
        if (terminados_.empty()) return std::nullopt;
        return *std::max_element(terminados_.begin(), terminados_.end());
    }
    int partidasTerminadas() const noexcept { return static_cast<int>(terminados_.size()); }
    void reiniciar() noexcept { puntaje_ = 0; }
private:
    int puntaje_{0};
    std::vector<int> terminados_;
};

class ColaDeComandos {
public:
    void agregar(char tecla) { std::lock_guard<std::mutex> lock(mutex_); teclas_.push_back(tecla); }
    std::optional<char> sacar() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (teclas_.empty()) return std::nullopt;
        char c = teclas_.front(); teclas_.erase(teclas_.begin()); return c;
    }
    std::size_t tamano() const { std::lock_guard<std::mutex> lock(mutex_); return teclas_.size(); }
private:
    mutable std::mutex mutex_;
    std::vector<char> teclas_;
};

class Juego {
public:
    explicit Juego(std::vector<Nivel> niveles) : niveles_(std::move(niveles)), pantalla_(60, 20, ' '), bunkers_(60, 20, 0) {
        if (niveles_.size() < 3) throw std::invalid_argument("se requieren al menos tres oleadas");
        comandos_ = {{'a', Comando::Izquierda}, {'A', Comando::Izquierda}, {'d', Comando::Derecha}, {'D', Comando::Derecha}, {' ', Comando::Disparar}, {'r', Comando::Reiniciar}, {'R', Comando::Reiniciar}, {'q', Comando::Salir}, {'Q', Comando::Salir}};
        cargarOleada();
    }
    void aplicarTecla(char tecla) {
        const auto it = comandos_.find(tecla);
        if (it == comandos_.end()) return;
        if (terminado_) {
            if (it->second == Comando::Reiniciar) reiniciar();
            else if (it->second == Comando::Salir) salir_ = true;
            return;
        }
        switch (it->second) {
            case Comando::Izquierda: nave_.mover(-1); break;
            case Comando::Derecha: nave_.mover(1); break;
            case Comando::Disparar:
                if (nave_.disparar(cuadro_)) proyectiles_.push_back(std::make_unique<Proyectil>(Vector2D{nave_.posicion().x, 18}, true));
                break;
            case Comando::Salir: salir_ = true; break;
            case Comando::Reiniciar: break;
        }
    }
    void avanzarCuadro() {
        if (terminado_ || salir_) return;
        ++cuadro_;
        for (auto& p : proyectiles_) p->actualizar(cuadro_);
        for (auto& e : enemigos_) {
            e->actualizar(cuadro_);
            if (auto disparo = e->disparar(cuadro_)) proyectiles_.push_back(std::make_unique<Proyectil>(*disparo, false));
        }
        resolverColisiones();
        std::erase_if(proyectiles_, [](const auto& p) {
            const auto pos = p->posicion(); return !p->activo() || pos.y < 0 || pos.y >= 20 || pos.x < 0 || pos.x >= 60;
        });
        std::erase_if(enemigos_, [](const auto& e) { return e->destruido(); });
        if (nave_.vidas() <= 0 || enemigoAlcanzoNave_) finalizar(false);
        else if (enemigos_.empty()) {
            if (oleada_ + 1 < static_cast<int>(niveles_.size())) { ++oleada_; cargarOleada(); }
            else finalizar(true);
        }
    }
    void procesarComandos(ColaDeComandos& cola) { while (auto c = cola.sacar()) aplicarTecla(*c); }
    void dibujar() {
        pantalla_ = Grilla<char>(60, 20, ' ');
        for (int y = 0; y < 20; ++y) for (int x = 0; x < 60; ++x) if (bunkers_.at(x, y) > 0) {
            const int r = bunkers_.at(x, y); pantalla_.at(x, y) = r == 3 ? '#' : (r == 2 ? '+' : '.');
        }
        for (const auto& e : enemigos_) e->dibujar(pantalla_);
        for (const auto& p : proyectiles_) p->dibujar(pantalla_);
        if (nave_.vidas() > 0) nave_.dibujar(pantalla_);
    }
    void imprimir(std::ostream& os = std::cout) {
        dibujar();
        os << "Puntos: " << marcador_.puntaje() << "   Vidas: " << nave_.vidas() << "   Oleada: " << (oleada_ + 1) << "\n";
        for (int y = 0; y < 20; ++y) { for (int x = 0; x < 60; ++x) os << pantalla_.at(x, y); os << '\n'; }
        if (terminado_) os << (gano_ ? "GANASTE" : "PERDISTE") << " | R: reiniciar | Q: salir\n";
        else os << "A/D: mover | ESPACIO: disparar | Q: salir\n";
    }
    void reiniciar() {
        nave_.reiniciar(); marcador_.reiniciar(); proyectiles_.clear(); enemigos_.clear(); oleada_ = 0; cuadro_ = 0;
        terminado_ = false; gano_ = false; enemigoAlcanzoNave_ = false; salir_ = false; cargarOleada();
    }
    bool terminado() const noexcept { return terminado_; }
    bool gano() const noexcept { return gano_; }
    bool salir() const noexcept { return salir_; }
    int oleadaActual() const noexcept { return oleada_ + 1; }
    int cuadro() const noexcept { return cuadro_; }
    int puntaje() const noexcept { return marcador_.puntaje(); }
    int vidas() const noexcept { return nave_.vidas(); }
    std::size_t cantidadEnemigos() const noexcept { return enemigos_.size(); }
    std::size_t cantidadProyectiles() const noexcept { return proyectiles_.size(); }
    NaveJugador& nave() noexcept { return nave_; }
    const Marcador& marcador() const noexcept { return marcador_; }
    void agregarEnemigoParaPrueba(std::unique_ptr<Enemigo> e) { enemigos_.push_back(std::move(e)); }
    void agregarProyectilParaPrueba(std::unique_ptr<Proyectil> p) { proyectiles_.push_back(std::move(p)); }
private:
    enum class Comando { Izquierda, Derecha, Disparar, Reiniciar, Salir };
    void cargarOleada() {
        proyectiles_.clear(); bunkers_ = Grilla<int>(60, 20, 0);
        for (int y = 0; y < static_cast<int>(niveles_[static_cast<std::size_t>(oleada_)].filas().size()); ++y) {
            const auto& fila = niveles_[static_cast<std::size_t>(oleada_)].filas()[static_cast<std::size_t>(y)];
            for (int x = 0; x < 60; ++x) {
                const char c = fila[static_cast<std::size_t>(x)];
                if (c == '#') bunkers_.at(x, y) = 3;
                else if (c == 'W') { auto e = std::make_unique<EnemigoRaso>(Vector2D{x, y}); e->establecerColumnaInicial(x); enemigos_.push_back(std::move(e)); }
                else if (c == 'M') enemigos_.push_back(std::make_unique<EnemigoZigzag>(Vector2D{x, y}));
                else if (c == 'N') enemigos_.push_back(std::make_unique<Nodriza>(Vector2D{x, y}));
                else if (c == 'C') enemigos_.push_back(std::make_unique<EnemigoCazador>(Vector2D{x, y}));
            }
        }
    }
    std::optional<std::size_t> buscarEnemigoEn(Vector2D pos) const {
        const auto it = std::find_if(enemigos_.begin(), enemigos_.end(), [&](const auto& e) {
            return e->posicion() == pos && !e->destruido();
        });
        if (it == enemigos_.end()) return std::nullopt;
        return static_cast<std::size_t>(std::distance(enemigos_.begin(), it));
    }
    void resolverColisiones() {
        for (auto& p : proyectiles_) {
            const auto pos = p->posicion();
            if (pos.x < 0 || pos.x >= 60 || pos.y < 0 || pos.y >= 20) { p->recibirImpacto(); continue; }
            if (bunkers_.at(pos.x, pos.y) > 0) { --bunkers_.at(pos.x, pos.y); p->recibirImpacto(); continue; }
            if (p->esDelJugador()) {
                const auto indice = buscarEnemigoEn(pos);
                if (indice) {
                    auto& enemigo = enemigos_[*indice];
                    enemigo->recibirImpacto();
                    if (enemigo->destruido()) marcador_.sumar(enemigo->puntos());
                    p->recibirImpacto();
                }
            } else if (pos == nave_.posicion()) { nave_.recibirImpacto(); p->recibirImpacto(); }
        }
        for (const auto& e : enemigos_) {
            const auto pos = e->posicion();
            if (pos.x >= 0 && pos.x < 60 && pos.y >= 0 && pos.y < 20) {
                if (bunkers_.at(pos.x, pos.y) > 0) bunkers_.at(pos.x, pos.y) = 0;
                if (pos.y >= 19) enemigoAlcanzoNave_ = true;
            }
        }
    }
    void finalizar(bool victoria) {
        if (!terminado_) marcador_.terminarPartida();
        terminado_ = true; gano_ = victoria;
    }
    std::vector<Nivel> niveles_;
    Grilla<char> pantalla_;
    Grilla<int> bunkers_;
    NaveJugador nave_;
    std::vector<std::unique_ptr<Enemigo>> enemigos_;
    std::vector<std::unique_ptr<Proyectil>> proyectiles_;
    Marcador marcador_;
    std::map<char, Comando> comandos_;
    int oleada_{0};
    int cuadro_{0};
    bool terminado_{false};
    bool gano_{false};
    bool salir_{false};
    bool enemigoAlcanzoNave_{false};
};

class ModoTerminal {
public:
    ModoTerminal() { activar(); }
    ~ModoTerminal() { restaurar(); }
    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;
private:
    void activar();
    void restaurar();
};




#pragma once


#include <chrono>
#include <iostream>
#include <optional>
#include <thread>

#include <poll.h>
#include <termios.h>
#include <unistd.h>

inline termios& configuracionOriginalDeLaTerminal() {
    static termios original;
    return original;
}


inline void activarModoCrudo() {
    tcgetattr(STDIN_FILENO, &configuracionOriginalDeLaTerminal());
    termios crudo = configuracionOriginalDeLaTerminal();
    crudo.c_lflag &= ~(ICANON | ECHO);
    crudo.c_cc[VMIN] = 1;
    crudo.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &crudo);
    std::cout << "\033[?25l" << std::flush;
}


inline void restaurarTerminal() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &configuracionOriginalDeLaTerminal());
    std::cout << "\033[?25h\033[0m" << std::endl;
}


inline std::optional<char> leerTecla(int milisegundos) {
    pollfd entrada;
    entrada.fd = STDIN_FILENO;
    entrada.events = POLLIN;
    entrada.revents = 0;
    if (poll(&entrada, 1, milisegundos) > 0) {
        char tecla;
        if (read(STDIN_FILENO, &tecla, 1) == 1) {
            return tecla;
        }
    }
    return std::nullopt;
}


inline void limpiarPantalla() {
    std::cout << "\033[2J\033[H" << std::flush;
}


inline void irAlInicio() {
    std::cout << "\033[H";
}

inline void esperarMilisegundos(int milisegundos) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milisegundos));
}


inline long long microsegundos() {
    return std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}



#include <atomic>
#include <exception>
#include <iomanip>
#include <mutex>
#include <numeric>
#include <vector>
#include <thread>

void ModoTerminal::activar() { activarModoCrudo(); }
void ModoTerminal::restaurar() { restaurarTerminal(); }

int main() {
    std::vector<Nivel> niveles;
    std::string fila1(60, ' '), fila2(60, ' '), fila3(60, ' ');
    fila1[10] = 'W'; fila1[20] = 'M'; fila1[30] = 'N'; fila1[40] = 'C';
    fila2[12] = '#'; fila2[13] = '#'; fila2[14] = '#';
    fila2[35] = 'W'; fila3[25] = 'M';
    niveles.emplace_back(std::vector<std::string>{fila1, fila2});
    niveles.emplace_back(std::vector<std::string>{fila3, fila2});
    niveles.emplace_back(std::vector<std::string>{fila1, fila3});

    try {
        Juego juego(std::move(niveles));
        ColaDeComandos cola;
        std::atomic<bool> terminarTeclado{false};
        std::exception_ptr error;
        std::exception_ptr errorTeclado;
        std::mutex mutexErrores;
        std::vector<long long> tiempos;
        int cuadros{0};
        {
            ModoTerminal modo;
            std::thread teclado([&] {
                try {
                    while (!terminarTeclado.load()) {
                        if (auto tecla = leerTecla(50)) cola.agregar(*tecla);
                    }
                } catch (...) {
                    std::lock_guard<std::mutex> lock(mutexErrores);
                    errorTeclado = std::current_exception();
                }
            });
            try {
                limpiarPantalla();
                while (!juego.salir()) {
                    const long long inicio = microsegundos();
                    juego.procesarComandos(cola);
                    juego.avanzarCuadro();
                    irAlInicio();
                    juego.imprimir();
                    const long long duracion = microsegundos() - inicio;
                    ++cuadros;
                    tiempos.push_back(duracion);
                    const int restante = 50 - static_cast<int>(duracion / 1000);
                    if (restante > 0) esperarMilisegundos(restante);
                }
            } catch (...) {
                error = std::current_exception();
            }
            terminarTeclado.store(true);
            if (teclado.joinable()) teclado.join();
        }
        if (error) std::rethrow_exception(error);
        if (errorTeclado) std::rethrow_exception(errorTeclado);
        const long long totalUs = std::accumulate(tiempos.begin(), tiempos.end(), 0LL);
        const auto peor = tiempos.empty() ? 0LL : *std::max_element(tiempos.begin(), tiempos.end());
        const auto lentos = std::count_if(tiempos.begin(), tiempos.end(), [](long long t) { return t > 16667; });
        std::cout << "Cuadros: " << cuadros << '\n';
        std::cout << "Promedio por cuadro: " << (cuadros ? totalUs / cuadros : 0) << " us\n";
        std::cout << "Peor cuadro: " << peor << " us\n";
        std::cout << "Cuadros sobre 16,7 ms: " << lentos << '\n';
        const auto mejor = juego.marcador().mejorPuntaje();
        if (mejor) std::cout << "Mejor puntaje: " << *mejor << '\n';
        else std::cout << "Mejor puntaje: ninguna partida terminada\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

