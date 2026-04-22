using System.IO.Ports;
using UnityEngine;
using UnityEngine.UI;
using TMPro;

public class Control_Arduino : MonoBehaviour
{
    [Header("Configuración")]
    public string puerto = "COM3";
    public int baudRate = 9600;

    [Header("UI")]
    public TMP_Text textoEstado;
    public TMP_Text textoComando;

    private SerialPort sp;
    private string ultimoComando = "";

    void Start()
    {
        // Abre la conexión serial con el Arduino al iniciar
        try
        {
            sp = new SerialPort(puerto, baudRate);
            sp.ReadTimeout = 50;
            sp.WriteTimeout = 50;
            sp.Open();
            ActualizarUI("Conectado a " + puerto, "---");
        }
        catch (System.Exception e)
        {
            Debug.LogError("Error puerto serial: " + e.Message);
            ActualizarUI("ERROR: " + e.Message, "---");
        }
    }

    void Update()
    {
        if (sp == null || !sp.IsOpen) return;

        // Lee las teclas WASD y asigna el comando correspondiente
        string comando = "";
        if (Input.GetKey(KeyCode.W)) comando = "F";
        else if (Input.GetKey(KeyCode.S)) comando = "B";
        else if (Input.GetKey(KeyCode.A)) comando = "L";
        else if (Input.GetKey(KeyCode.D)) comando = "R";

        // Solo envía si el comando cambió (evita envíos repetidos)
        if (comando != "" && comando != ultimoComando)
        {
            Enviar(comando);
            ultimoComando = comando;
        }

        // Al soltar cualquier tecla, detiene el carro
        if (Input.GetKeyUp(KeyCode.W) || Input.GetKeyUp(KeyCode.S) ||
            Input.GetKeyUp(KeyCode.A) || Input.GetKeyUp(KeyCode.D))
        {
            Enviar("S");
            ultimoComando = "";
        }

        // Lee mensajes que el Arduino envía por serial (opcional)
        try
        {
            if (sp.BytesToRead > 0)
            {
                string linea = sp.ReadLine().Trim();
                ActualizarUI("Conectado", linea);
            }
        }
        catch { }
    }

    void Enviar(string cmd)
    {
        try
        {
            sp.Write(cmd);
            ActualizarUI("Conectado a " + puerto, "Enviando: " + cmd);
        }
        catch (System.Exception e)
        {
            Debug.LogError("Error al enviar: " + e.Message);
        }
    }

    // Actualiza los textos de la interfaz visual
    void ActualizarUI(string estado, string comando)
    {
        if (textoEstado != null) textoEstado.text = estado;
        if (textoComando != null) textoComando.text = comando;
    }

    // Se ejecuta automáticamente cuando cierras Unity o paras el Play
    void OnApplicationQuit()
    {
        if (sp != null && sp.IsOpen)
        {
            sp.Write("S"); // detiene el carro antes de cerrar
            sp.Close();    // libera el puerto COM
        }
    }
}