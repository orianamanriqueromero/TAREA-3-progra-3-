#include <iostream>
#include <string>
#include <map>
#include <list>
#include <functional>



class Entity {
private:
 std::string nombre;
 int vida;
 int vida_max;
 int x,y;
 int xo, yo;


public:

 // métodos
 void move(int newx, int newy);
 void move_origin();
 void heal(int n);
 void damage(int n);
 void reset();
 std::string toString() const;

// constructor
 Entity(const std::string& nombre) {
    this->nombre = nombre;
    vida = 100;
    vida_max = 100;
    x = 0;
    y = 0;
    xo = 0;
    yo = 0;
 }
};

//implementar metodo heal (heal debe ser positivo verificación)
void Entity::heal(int n) {
 if (n<0) {
  std::cout << "cantidad invalidad (solo cantidad positiva )" << std::endl;
  return;
 }
 else { vida+=n;
   if (vida>vida_max) {
   vida=vida_max;
   }
 }
}

// implementar metodo damage (vida no puede ser engativa )
void Entity::damage(int n) {
 //validación de argumentos
 if (n<0) {
  std::cout << "cantidad invalida (solo cantidad positiva)" << std::endl;
  return;
 }
 vida-=n;
 //validación de argumentos
 if (vida<0) {
   vida=0;
 }
}

void Entity::reset() {
 x=xo;
 y=yo;
 vida=vida_max;

}


void Entity::move(int newx, int newy) {
 //validación de argumentos
 if (newx<0 || newy<0) {
  std::cout << "Posición invalida (solo coordenadas positivas) " << std::endl;
  return;
 }
 x=newx;
 y=newy;
}

void Entity::move_origin() {
 x=xo;
 y=yo;
}

std::string Entity::toString() const {
 return "Nombre: " + nombre + " | Vida: " + std::to_string(vida) +"/" + std::to_string(vida_max) +
        " | Pos: (" + std::to_string(x) +","+ std::to_string(y) + ")";
}
//implementación de la funcion libre
void statusCommand(Entity& e, const std::list<std::string>& args) {
 std::cout << e.toString() << std::endl;
}

// fin de la implementación de la funcion libre

//defincion del tipo command : funcion q recibe lista de strings y devuelve vacio
using Command = std::function<void(const std::list<std::string>&)>;
class CommandCenter {
private:
 //creación de un mapa:
 //key (string) = nombre del comando (heal, move, damage)
 // value (Command) = función que se ejecuta con ese comando
 std::map<std::string, Command> commands;

public:
 void registerCommand(const std::string& name, Command cmd) {
  commands[name] = cmd;
 }

 //ejecución dinámica de comandos (Busca el comando en el mapa, verifica si existe y ejecuta la función)
 void execute(const std::string& name, const std::list<std::string>& args) {
  // Uso de iteradores para recorrer los argumentos
  auto it = commands.find(name);

  if (it == commands.end()) {
   std::cout << "Command not found" << std::endl;
   return;
  }

  it->second(args);
 }
};

// FIN CLASE ENTITY




//CREACIÓN DE FUNCTOR

class ResetCommand {
private:
 Entity& e;

public:
 ResetCommand(Entity& entity) : e(entity) {}

 void operator()(const std::list<std::string>& args) {
  e.reset();
 }
};
// FIN DE FUNCTOR


//DEFINCION DEL MAIN
int main() {
 Entity e("Hero");
 CommandCenter center;

 // poner heal en el mapa (se usa funcion lambda)
 center.registerCommand("heal", [&](const std::list<std::string>& args) {
     int n = std::stoi(*args.begin());
     e.heal(n);
 });

 // poner damage en el mapa con funcion lambda
 center.registerCommand("damage", [&](const std::list<std::string>& args) {
    if (args.empty()) {
        std::cout << "Missing argument" << std::endl;
        return;
    }

    int n = std::stoi(*args.begin());
    e.damage(n);
});
 // poner move en el mapa (se usa funcion lambda)

 center.registerCommand("move", [&](const std::list<std::string>& args) {
    if (args.size() != 2) {
        std::cout << "Invalid arguments" << std::endl;
        return;
    }

    auto it = args.begin();
    int x = std::stoi(*it);
    ++it;
    int y = std::stoi(*it);

    e.move(x, y);
});



 //ejemplos de ejecucion
 //bloque validación de positivos
 std::cout << "ejemplo que muestra validación de positivos en heal \n";
 center.execute("heal", {"-50"});
 std::cout << e.toString() << std::endl;

 std::cout << "ejemplo que muestra validación de positivos en damge \n";
 center.execute("damage", {"-20"});
 std::cout << e.toString() << std::endl;

 std::cout << "ejemplo que muestra validación de positivos en la posición: \n";
 center.execute("move", {"-10", "20"});
 std::cout << e.toString() << std::endl;

 //fin bloque validación de positivos

 std::cout << "ejemplo que muestra que ocurre con heal cuando la vida ya está en el máximo: \n";
 center.execute("heal", {"50"});
 std::cout << e.toString() << std::endl;


 std::cout << "ejemplo que muestra como la vida disminuye con damage: \n";
 center.execute("damage", {"20"});
 std::cout << e.toString() << std::endl;


 std::cout << "ejemplo que muestra la implementación del tope en la vida (cuanndo la sanación depasa 100): \n";
 center.execute("heal", {"30"});
 std::cout << e.toString() << std::endl;

 std::cout << "ejemplo que muestra como disminuye la vida con damage: \n";
 center.execute("damage", {"20"});
 std::cout << e.toString() << std::endl;

 std::cout << "ejemplo que muestra que el daño se conserva mientras que la posción cambiaba: \n";
 center.execute("move", {"10", "20"});
 std::cout << e.toString() << std::endl;

 std::cout << "implementación de la función libre para saber el status (estado actual sin modificaciones) \n";
 center.registerCommand("status", [&](const std::list<std::string>& args) {
    statusCommand(e, args);
 });
 // ejecucion de la funcion libre
 center.execute("status", {});

 // ejecucion de reset (con fuctor )
 std::cout << "implementación de un functor para resetear los comandos\n";
 center.registerCommand("reset", ResetCommand(e));
 center.execute("reset", {});
 center.execute("status", {}); //ayuda de la función libre

 return 0;
}