
from flask import Flask, jsonify, send_from_directory, abort
from dotenv import load_dotenv
import requests
import os

# ==========================================
# CONFIGURACION DE AQUA SAFE
# ==========================================

# Cargar los datos privados del archivo .env
load_dotenv()

app = Flask(__name__)

# Carpeta donde estan nuestros archivos HTML
CARPETA = os.path.dirname(os.path.abspath(__file__))

# Obtener los datos de Ubidots
TOKEN = os.getenv("UBIDOTS_TOKEN")
PH_ID = os.getenv("UBIDOTS_PH_ID")
TURBIDITY_ID = os.getenv("UBIDOTS_TURBIDITY_ID")

# Direccion de la API de Ubidots
URL = "https://industrial.api.ubidots.com/api/v1.6/variables/"


# ==========================================
# OBTENER MEDICIONES DE UBIDOTS
# ==========================================

def obtener_mediciones(variable_id):

    # Construimos la direccion de la variable
    direccion = URL + variable_id + "/values/"

    # Token para acceder a los datos
    headers = {
        "X-Auth-Token": TOKEN
    }

    # Cantidad de mediciones que consultaremos
    parametros = {
        "page_size": 100
    }

    # Consultar los datos de Ubidots
    respuesta = requests.get(
        direccion,
        headers=headers,
        params=parametros,
        timeout=15
    )

    # Comprobar que no hubo errores
    respuesta.raise_for_status()

    datos = respuesta.json()

    mediciones = []

    # Guardar el valor y la fecha de cada medicion
    for dato in datos.get("results", []):

        mediciones.append({
            "value": dato["value"],
            "timestamp": dato["timestamp"]
        })

    # Ordenar las mediciones de la mas antigua
    # a la mas reciente
    mediciones.sort(
        key=lambda dato: dato["timestamp"]
    )

    return mediciones


# ==========================================
# API DE AQUA SAFE
# ==========================================

# Esta direccion enviara los datos a nuestras
# paginas HTML

@app.route("/api/mediciones")
def mediciones():

    # Verificar que tenemos la configuracion
    if not TOKEN or not PH_ID or not TURBIDITY_ID:

        return jsonify({
            "error": "Falta configurar Ubidots"
        }), 500

    try:

        # Obtener las mediciones reales de pH
        ph = obtener_mediciones(PH_ID)

        # Obtener las mediciones reales de turbidez
        turbidez = obtener_mediciones(TURBIDITY_ID)

        # Enviar los datos a nuestra pagina
        return jsonify({
            "ph": ph,
            "turbidez": turbidez
        })

    except requests.RequestException as error:

        print("Error al consultar Ubidots:", error)

        return jsonify({
            "error": "No se pudieron obtener las mediciones"
        }), 502


# ==========================================
# MOSTRAR LA PAGINA PRINCIPAL
# ==========================================

@app.route("/")
def inicio():

    return send_from_directory(
        CARPETA,
        "AquaSafe.html"
    )


# ==========================================
# MOSTRAR LAS DEMAS PAGINAS
# ==========================================

# Solo permitimos abrir los archivos
# que pertenecen a nuestra pagina web

ARCHIVOS_PERMITIDOS = {
    "AquaSafe.html",
    "Ph_History.html",
    "Turbidity history.html",
    "profile.html",
    "Logo.png"
}


@app.route("/<path:archivo>")
def mostrar_archivo(archivo):

    if archivo not in ARCHIVOS_PERMITIDOS:
        abort(404)

    return send_from_directory(
        CARPETA,
        archivo
    )


# ==========================================
# INICIAR SERVIDOR AQUA SAFE
# ==========================================

if __name__ == "__main__":

    app.run(
        host="127.0.0.1",
        port=5000,
        debug=False
    )
