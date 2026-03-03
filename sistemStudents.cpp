#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;

class Estudiante
{
public:
    int carnet;
    string nombre;
    string apellido;
    string carrera;
    int semestre;
};

class Curso
{
public:
    int codigo;
    string nombre;
    int creditos;
    int semestre;
    string carrera;
};

class Nota
{
public:
    int carnet;
    int codigoCurso;
    double nota;
    string ciclo;
    int anio;
};


class Sistema
{
private:
    vector<Estudiante> estudiantes;
    vector<Curso> cursos;
    vector<Nota> notas;

public:

    void cargarEstudiantes(string nombreArchivo)
    {
        ifstream archivo(nombreArchivo);
        string linea;

        while (getline(archivo, linea))
        {
            stringstream ss(linea);
            string token;

            Estudiante e;

            getline(ss, token, ',');
            e.carnet = stoi(token);

            getline(ss, e.nombre, ',');
            getline(ss, e.apellido, ',');
            getline(ss, e.carrera, ',');

            getline(ss, token, ',');
            e.semestre = stoi(token);

            estudiantes.push_back(e);
        }

        cout << "Estudiantes cargados: " << estudiantes.size() << endl;
    }

    void cargarCursos(string nombreArchivo)
    {
        ifstream archivo(nombreArchivo);
        string linea;

        while (getline(archivo, linea))
        {
            stringstream ss(linea);
            string token;

            Curso c;

            getline(ss, token, ',');
            c.codigo = stoi(token);

            getline(ss, c.nombre, ',');

            getline(ss, token, ',');
            c.creditos = stoi(token);

            getline(ss, token, ',');
            c.semestre = stoi(token);

            getline(ss, c.carrera, ',');

            cursos.push_back(c);
        }

        cout << "Cursos cargados: " << cursos.size() << endl;
    }

    void cargarNotas(string nombreArchivo)
    {
        ifstream archivo(nombreArchivo);
        string linea;

        while (getline(archivo, linea))
        {
            stringstream ss(linea);
            string token;

            Nota n;

            getline(ss, token, ',');
            n.carnet = stoi(token);

            getline(ss, token, ',');
            n.codigoCurso = stoi(token);

            getline(ss, token, ',');
            n.nota = stod(token);

            getline(ss, n.ciclo, ',');

            getline(ss, token, ',');
            n.anio = stoi(token);

            notas.push_back(n);
        }

        cout << "Notas cargadas: " << notas.size() << endl;
    }

    double promedio(vector<double> v)
    {
        double suma = 0;
        for (double x : v)
            suma += x;
        return v.empty() ? 0 : suma / v.size();
    }

    double desviacion(vector<double> v)
    {
        double prom = promedio(v);
        double suma = 0;
        for (double x : v)
            suma += pow(x - prom, 2);
        return v.empty() ? 0 : sqrt(suma / v.size());
    }

    double mediana(vector<double> v)
    {
        if (v.empty())
            return 0;
        sort(v.begin(), v.end());
        int n = v.size();
        if (n % 2 == 0)
            return (v[n / 2 - 1] + v[n / 2]) / 2;
        else
            return v[n / 2];
    }

    void reporteEstadisticasCurso()
    {
        ofstream html("reporte_cursos.html");

        html << "<h1>Estadísticas por Curso</h1>";

        for (Curso c : cursos)
        {

            vector<double> calificaciones;

            for (Nota n : notas)
                if (n.codigoCurso == c.codigo)
                    calificaciones.push_back(n.nota);

            if (calificaciones.empty())
                continue;

            html << "<h2>" << c.nombre << "</h2>c";
            html << "Cantidad: " << calificaciones.size() << "<br>";
            html << "Promedio: " << promedio(calificaciones) << "<br>";
            html << "Máxima: " << *max_element(calificaciones.begin(), calificaciones.end()) << "<br>";
            html << "Mínima: " << *min_element(calificaciones.begin(), calificaciones.end()) << "<br>";
            html << "Desviación: " << desviacion(calificaciones) << "<br>";
            html << "Mediana: " << mediana(calificaciones) << "<br><br>";
        }

        html.close();
        cout << "Reporte generado: reporte_cursos.html\n";
    }

    void reporteRendimientoEstudiante()
    {
        ofstream html("reporte_estudiantes.html");

        html << "<h1>Rendimiento por Estudiante</h1>";

        for (Estudiante e : estudiantes)
        {

            vector<double> calificaciones;
            int aprobados = 0;
            int reprobados = 0;
            int creditos = 0;

            for (Nota n : notas)
            {
                if (n.carnet == e.carnet)
                {
                    calificaciones.push_back(n.nota);

                    if (n.nota >= 61)
                    {
                        aprobados++;
                        for (Curso c : cursos)
                            if (c.codigo == n.codigoCurso)
                                creditos += c.creditos;
                    }
                    else
                    {
                        reprobados++;
                    }
                }
            }

            html << "<h3>" << e.nombre << " " << e.apellido << "</h3>";
            html << "Carnet: " << e.carnet << "<br>";
            html << "Carrera: " << e.carrera << "<br>";
            html << "Promedio: " << promedio(calificaciones) << "<br>";
            html << "Aprobados: " << aprobados << "<br>";
            html << "Reprobados: " << reprobados << "<br>";
            html << "Créditos: " << creditos << "<br><br>";
        }

        html.close();
        cout << "Reporte generado: reporte_estudiantes.html\n";
    }

    void reporteTop10()
    {

        struct Resultado
        {
            Estudiante est;
            double promedio;
        };

        vector<Resultado> resultados;

        for (Estudiante e : estudiantes)
        {

            vector<double> calificaciones;

            for (Nota n : notas)
                if (n.carnet == e.carnet)
                    calificaciones.push_back(n.nota);

            if (!calificaciones.empty())
            {
                Resultado r;
                r.est = e;
                r.promedio = promedio(calificaciones);
                resultados.push_back(r);
            }
        }

        sort(resultados.begin(), resultados.end(),
             [](Resultado a, Resultado b)
             {
                 return a.promedio > b.promedio;
             });

        ofstream html("reporte_top10.html");
        html << "<h1>Top 10 Mejores Estudiantes</h1>";

        int limite = min(10, (int)resultados.size());

        for (int i = 0; i < limite; i++)
        {

            html << "<h3>Posición " << i + 1 << "</h3>";
            html << "Carnet: " << resultados[i].est.carnet << "<br>";
            html << "Nombre: " << resultados[i].est.nombre << " "
                 << resultados[i].est.apellido << "<br>";
            html << "Carrera: " << resultados[i].est.carrera << "<br>";
            html << "Semestre: " << resultados[i].est.semestre << "<br>";
            html << "Promedio: " << resultados[i].promedio << "<br><br>";
        }

        html.close();
        cout << "Reporte generado: reporte_top10.html\n";
    }

    void reporteMayorReprobacion()
    {

        struct InfoCurso
        {
            Curso curso;
            int total;
            int aprobados;
            int reprobados;
            double porcentaje;
        };

        vector<InfoCurso> resultados;

        for (Curso c : cursos)
        {

            int total = 0;
            int aprobados = 0;
            int reprobados = 0;

            for (Nota n : notas)
            {
                if (n.codigoCurso == c.codigo)
                {
                    total++;
                    if (n.nota >= 61)
                        aprobados++;
                    else
                        reprobados++;
                }
            }

            if (total > 0)
            {
                InfoCurso info;
                info.curso = c;
                info.total = total;
                info.aprobados = aprobados;
                info.reprobados = reprobados;
                info.porcentaje = (double)reprobados * 100 / total;
                resultados.push_back(info);
            }
        }

        sort(resultados.begin(), resultados.end(),
             [](InfoCurso a, InfoCurso b)
             {
                 return a.porcentaje > b.porcentaje;
             });

        ofstream html("reporte_reprobacion.html");
        html << "<h1>Cursos con Mayor Índice de Reprobación</h1>";

        for (auto r : resultados)
        {

            html << "<h3>" << r.curso.nombre << "</h3>";
            html << "Código: " << r.curso.codigo << "<br>";
            html << "Total: " << r.total << "<br>";
            html << "Aprobados: " << r.aprobados << "<br>";
            html << "Reprobados: " << r.reprobados << "<br>";
            html << "Porcentaje Reprobación: "
                 << r.porcentaje << "%<br><br>";
        }

        html.close();
        cout << "Reporte generado: reporte_reprobacion.html\n";
    }
    void reporteAnalisisCarrera()
    {

        ofstream html("reporte_carrera.html");
        html << "<h1>Análisis por Carrera</h1>";

        map<string, vector<Estudiante>> estudiantesPorCarrera;
        map<string, vector<Curso>> cursosPorCarrera;

        for (Estudiante e : estudiantes)
            estudiantesPorCarrera[e.carrera].push_back(e);

        for (Curso c : cursos)
            cursosPorCarrera[c.carrera].push_back(c);

        for (auto par : estudiantesPorCarrera)
        {

            string carrera = par.first;
            vector<Estudiante> listaEst = par.second;

            vector<double> todasNotas;

            map<int, int> distribucionSemestres;

            for (Estudiante e : listaEst)
            {

                distribucionSemestres[e.semestre]++;

                for (Nota n : notas)
                    if (n.carnet == e.carnet)
                        todasNotas.push_back(n.nota);
            }

            html << "<h2>" << carrera << "</h2>";
            html << "Total Estudiantes: "
                 << listaEst.size() << "<br>";

            html << "Promedio General Carrera: "
                 << promedio(todasNotas) << "<br>";

            html << "Cursos Disponibles: "
                 << cursosPorCarrera[carrera].size() << "<br>";

            html << "Distribución por Semestre:<br>";

            for (auto d : distribucionSemestres)
                html << "Semestre " << d.first
                     << ": " << d.second << "<br>";

            html << "<br>";
        }

        html.close();
        cout << "Reporte generado: reporte_carrera.html\n";
    }
};

int main()
{

    Sistema sistema;
    int opcion;

    do
    {
        cout << "\n==========================================\n";
        cout << "SISTEMA DE ANÁLISIS ACADÉMICO\n";
        cout << "==========================================\n";
        cout << "1. Cargar archivo de estudiantes\n";
        cout << "2. Cargar archivo de cursos\n";
        cout << "3. Cargar archivo de notas\n";
        cout << "4. Generar Reporte: Estadísticas por Curso\n";
        cout << "5. Generar Reporte: Rendimiento por Estudiante\n";
        cout << "6. Generar Reporte: Top 10 Mejores Estudiantes\n";
        cout << "7. Generar Reporte: Cursos con Mayor Reprobación\n";
        cout << "8. Generar Reporte: Análisis por Carrera\n";
        cout << "9. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            sistema.cargarEstudiantes("estudiantes.lfp");
            break;
        case 2:
            sistema.cargarCursos("cursos.lfp");
            break;
        case 3:
            sistema.cargarNotas("notas.lfp");
            break;
        case 4:
            sistema.reporteEstadisticasCurso();
            break;
        case 5:
            sistema.reporteRendimientoEstudiante();
            break;
        case 6:
            sistema.reporteTop10();
            break;

        case 7:
            sistema.reporteMayorReprobacion();
            break;

        case 8:
            sistema.reporteAnalisisCarrera();
            break;
        }

    } while (opcion != 9);

    return 0;
}