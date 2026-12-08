import py_compile
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


RAIZ = Path(__file__).resolve().parents[1]


class Traduccion(unittest.TestCase):
    def setUp(self):
        carpeta = tempfile.TemporaryDirectory()
        self.addCleanup(carpeta.cleanup)
        self.salida = Path(carpeta.name) / "programa.py"

    def traducir(self, fuente, destino=None):
        return subprocess.run(
            [RAIZ / "pascal2python", fuente, destino or self.salida],
            capture_output=True, text=True, timeout=5,
        )

    def test_ejemplo_completo(self):
        proceso = self.traducir(RAIZ / "ejemplo.pas")
        self.assertEqual(proceso.returncode, 0, proceso.stderr)
        salida = subprocess.check_output([sys.executable, self.salida], text=True, timeout=5)
        self.assertEqual(salida.splitlines(), [
            "x es menor que y",
            *(f"x =  {n}" for n in range(10, 15)),
            *(f"Iteración:  {n}" for n in range(1, 6)),
            "Programa terminado",
        ])

    def test_else_anidado_y_limite_compuesto(self):
        fuente = self.salida.with_suffix(".pas")
        fuente.write_text("""program Ramas;
            var i: integer;
            begin
                if true then if false then writeln('oculto') else writeln('interno');
                if false then writeln('oculto') else writeln('externo');
                for i := 3 to 2 do writeln('oculto');
                for i := 2 to 1 + 2 do writeln(i)
            end.""")
        proceso = self.traducir(fuente)
        self.assertEqual(proceso.returncode, 0, proceso.stderr)
        salida = subprocess.check_output([sys.executable, self.salida], text=True, timeout=5)
        self.assertEqual(salida.splitlines(), ["interno", "externo", "2", "3"])

    def test_fermat_compila(self):
        proceso = self.traducir(RAIZ / "Fermat.pas")
        self.assertEqual(proceso.returncode, 0, proceso.stderr)
        py_compile.compile(str(self.salida), doraise=True)

    def test_error_preserva_salida(self):
        self.salida.write_text("contenido previo")
        fuente = self.salida.with_suffix(".pas")
        fuente.write_text("program Incompleto; begin")
        self.assertNotEqual(self.traducir(fuente).returncode, 0)
        self.assertEqual(self.salida.read_text(), "contenido previo")
        self.assertNotEqual(self.traducir(fuente, fuente).returncode, 0)
        self.assertEqual(fuente.read_text(), "program Incompleto; begin")
