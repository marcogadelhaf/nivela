#!/usr/bin/env python3
"""Gera web/preview.html a partir de firmware/nivela/controle.h.

O preview abre direto no navegador, sem ESP32: as respostas do servidor
(/pitch, /up, /down e troca de modo) são simuladas no próprio navegador.

Uso: python3 tools/gerar_preview.py
"""
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
ORIGEM = RAIZ / "firmware" / "nivela" / "controle.h"
DESTINO = RAIZ / "web" / "preview.html"

SIMULADOR = """<script>
/* Simulador do ESP32 (somente no preview) */
(function () {
  var NOMES = { manual: 'MANUAL', autoAlto: 'AUTOMÁTICO ALTO', autoMedio: 'AUTOMÁTICO MÉDIO' };
  var ALVO = { autoAlto: 25, autoMedio: 0 };
  var modo = 'manual', pitch = 3.2;

  setInterval(function () {
    if (modo !== 'manual') pitch += (ALVO[modo] - pitch) * 0.08;
  }, 100);

  window.fetch = function (url) {
    if (url === '/up') pitch = Math.min(90, pitch + 5);
    if (url === '/down') pitch = Math.max(-90, pitch - 5);
    var jitter = (Math.random() - 0.5) * 0.2;
    return Promise.resolve(new Response(String((pitch + jitter).toFixed(2))));
  };

  document.addEventListener('DOMContentLoaded', function () {
    var app = document.getElementById('app');
    document.querySelectorAll('.mode').forEach(function (el) {
      el.addEventListener('click', function (e) {
        e.preventDefault();
        modo = el.dataset.modo;
        document.querySelectorAll('.mode').forEach(function (m) { m.classList.toggle('on', m === el); });
        document.getElementById('nomeModo').textContent = NOMES[modo];
        app.classList.toggle('off', modo !== 'manual');
        app.classList.toggle('auto', modo !== 'manual');
      });
    });
  });
})();
</script>
"""


def main():
    fonte = ORIGEM.read_text(encoding="utf-8")
    html = fonte.split('R"rawliteral(', 1)[1].rsplit(')rawliteral"', 1)[0]
    for marcador, valor in {
        "{{NOME_MODO}}": "MANUAL",
        "{{CLASSE_MANUAL}}": " on",
        "{{CLASSE_ALTO}}": "",
        "{{CLASSE_MEDIO}}": "",
        "{{CLASSE_SERVO}}": "",
    }.items():
        html = html.replace(marcador, valor)
    html = html.replace("<script>", SIMULADOR + "<script>", 1)
    DESTINO.write_text(html, encoding="utf-8")
    print(f"Gerado: {DESTINO.relative_to(RAIZ)}")


if __name__ == "__main__":
    main()
