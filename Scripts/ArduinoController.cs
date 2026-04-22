using UnityEngine;
using System.IO.Ports;
using System.Threading.Tasks;

public class Luces : MonoBehaviour
{
    SerialPort puerto;
    string buffer = "";

    public Light luz1;
    public Light luz2;
    public Light luz3;
    public Light luz4;

    public float intensidadMax = 5f;

    int prevB1 = 0, prevB2 = 0, prevB3 = 0, prevB4 = 0;

    bool estadoLuz1 = false;
    bool estadoLuz2 = false;
    bool estadoLuz3 = false;
    bool estadoLuz4 = false;

    void Start()
    {
        puerto = new SerialPort("COM5", 9600);
        puerto.DtrEnable = true;
        puerto.Open();

        _ = ReceiveLoop();
    }

    async Task ReceiveLoop()
    {
        try
        {
            while (puerto != null && puerto.IsOpen)
            {
                buffer += puerto.ReadExisting();

                if (buffer.Contains("\n"))
                {
                    string[] lineas = buffer.Split('\n');

                    foreach (string linea in lineas)
                    {
                        if (!string.IsNullOrWhiteSpace(linea))
                        {
                            Debug.Log("Data: " + linea);
                            ProcesarDatos(linea.Trim());
                        }
                    }

                    buffer = "";
                }

                await Task.Delay(50);
            }
        }
        catch (System.Exception ex)
        {
            Debug.LogError("Error serial: " + ex.Message);
        }
    }

    void ProcesarDatos(string data)
    {
        try
        {
            string[] partes = data.Split(',');

            if (partes.Length != 5) return;

            int b1 = int.Parse(partes[0]);
            int b2 = int.Parse(partes[1]);
            int b3 = int.Parse(partes[2]);
            int b4 = int.Parse(partes[3]);
            int pot = int.Parse(partes[4]);

            float intensidad = (pot / 1023f) * intensidadMax;

            if (b1 == 1 && prevB1 == 0) estadoLuz1 = !estadoLuz1;
            if (b2 == 1 && prevB2 == 0) estadoLuz2 = !estadoLuz2;
            if (b3 == 1 && prevB3 == 0) estadoLuz3 = !estadoLuz3;
            if (b4 == 1 && prevB4 == 0) estadoLuz4 = !estadoLuz4;

            prevB1 = b1;
            prevB2 = b2;
            prevB3 = b3;
            prevB4 = b4;

              luz1.enabled = estadoLuz1;
            luz2.enabled = estadoLuz2;
            luz3.enabled = estadoLuz3;
            luz4.enabled = estadoLuz4;

            luz1.intensity = intensidad;
            luz2.intensity = intensidad;
            luz3.intensity = intensidad;
            luz4.intensity = intensidad;
        }
        catch
        {
            Debug.LogWarning("Error parseando datos: " + data);
        }
    }

    void OnDestroy()
    {
        if (puerto != null && puerto.IsOpen)
            puerto.Close();
    }
}