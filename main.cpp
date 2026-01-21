#include <iostream>
#include <locale.h>
#include <stdlib.h>
using namespace std;

int main()
{
    setlocale(LC_ALL,"portuguese");
    int n;  //opção escolha inicio
    char opc[2]; //opções 0=s/n ; 1=l/u
    int valor[9]= {36,0,18,0,0,0,0,0,0}; /*dados armazenados 0=qtd leito rest ; 1= qtd casos Confirmados; 2=qtd uti rest; 3=em recuperação; 4=obito;
    5=qtd pacientes internados leito; 6=qtd pacientes internados uti; 7=qtd pacientes recuperados; 8=qtd de pacientes em recuperação sem internação.*/
    do
    {
        cout << "\n******** MENU DE OPERAÇÕES (COVID-19) ******* \n* 1 - REGISTRO DE NOVO CASO                 * \n* 2 - REGISTRO DE INTERNAÇÃO                * \n* 3 - REGISTRO DE DESOCUPAÇÃO DE LEITO/UTI  * \n* 4 - REGISTRO DE RECUPERAÇÃO               * \n* 5 - REGISTRO DE ÓBITO                     * \n* 6 - BOLETIM EPIDEMIOLÓGICO PARCIAL        * \n* 7 - ENCERRAR PROGRAMA                     * \n********************************************* \nCódigo de operação (1-7): ";

        cin >> n;

        switch(n)
        {
        case 1:
            cout << "\nPaciente em internação? (S/N): ";
            cin >> opc[0];
            if(opc[0]=='S' || opc[0]=='s')
            {

                cout << "\n***** UNIDADES DE INTERNAÇÃO DISPONÍVEIS *****\n* L - LEITO CLÍNICO                    -> "<<valor[0]<<" *\n* U - UNIDADE DE TRATAMENTO INTENSIVO  -> "<< valor[2]<<" *\n**********************************************\n";
                cout << "\nTipo de Unidade de Internação (L/U) : ";
                cin >> opc[1];
                if(opc[1]=='L' || opc[1]=='l')
                {

                    cout << "\nConfirmação de registro de internação de Paciente em Leito Clínico!\n";
                    valor[0]--; //qtd leito rest
                    valor[1]++; //qtd casos Confirmados
                    valor[3]++; //em recuperação
                    valor[5]++; //qtd pacientes internados leito
                }
                else if(opc[1]=='U' || opc[1]=='u')
                {

                    cout << "\nConfirmação de registro de internação de Paciente em UTI!\n";
                    valor[2]--; //qtd uti rest
                    valor[1]++; //qtd casos Confirmados
                    valor[3]++; //em recuperação
                    valor[6]++; //qtd pacientes internados uti
                }
            }
            else
            {
                valor[1]++; //qtd casos Confirmados
                valor[3]++; //em recuperação
                valor[8]++; //qtd de pacientes em recuperação sem internação
            }
            break;

        case 2:
            cout << "\n***** UNIDADES DE INTERNAÇÃO DISPONÍVEIS *****\n* L - LEITO CLÍNICO                    -> "<< valor[0]<<" *\n* U - UNIDADE DE TRATAMENTO INTENSIVO  -> "<< valor[2] <<" *\n**********************************************\n";
            cout << "\nTipo de Unidade de Internação (L/U) : ";
            cin >> opc[1];
            if((opc[1]=='L' || opc[1]=='l') and (valor[0]>0 and valor[3]>0))
            {

                cout << "\nConfirmação de registro de internação de Paciente em Leito Clínico!\n";
                valor[0]--; //qtd leito rest
                valor[5]++; //qtd pacientes internados leito
                valor[8]--; //qtd de pacientes em recuperação sem internação
            }
            else if((opc[1]=='U' || opc[1]=='u') and (valor[2]>0 and valor[3]>0))
            {

                cout << "\nConfirmação de registro de internação de Paciente em UTI!\n";
                valor[2]--; //qtd uti rest
                valor[6]++; //qtd pacientes internados uti
                valor[8]--; //qtd de pacientes em recuperação sem internação
            }
            else
            {
                cout << "\nCapacidade total atingida ou não há pacientes registrados em recuperação!\n";
            }
            break;

        case 3:
            cout << "\n***** QUANTIDADE DE PACIENTES INTERNADOS *****\n* L - LEITO CLÍNICO                     -> "<< valor[5] <<" *\n* U - UNIDADE DE TRATAMENTO INTENSIVO   -> "<< valor[6]<<" *\n**********************************************\n";
            cout << "\nTipo de unidade de internação (L/U): ";
            cin >> opc[1];
            if ((opc[1] == 'L' || opc[1] == 'l') and (valor[5]>0))
            {
                cout << "\nConfirmação de registro de desocupação de leito clínico!\n";
                valor[3]--; //em recuperação
                valor[5]--; //qtd pacientes internados leito
                valor[7]++; //qtd pacientes recuperados
            }
            else if ((opc[1] == 'U' || opc[1] == 'u') and (valor[6]>0))
            {
                cout << "\nConfirmação de registro de desocupação de UTI!\n";
                valor[3]--; //em recuperação
                valor[6]--; //qtd pacientes internados uti
                valor[7]++; //qtd pacientes recuperados
            }
            else
            {
                cout << "\nNão há nenhum paciente internado na unidade de internação indicada!\n";
            }
            break;

        case 4:
            if(valor[8]>0)
            {
                valor[3]--; //em recuperação
                valor[7]++; //qtd pacientes recuperados
                valor[8]--; //qtd de pacientes em recuperação sem internação
                cout << "\nRegistro de recuperação confirmado! Há ainda "<< valor[8] <<" caso(s) ativo(s) sem internação!\n";
            }
            else
            {
                cout <<"\nNão há nenhum paciente sem internação em recuperação!\n";
            }
            break;

        case 5:
            cout << "\nPaciente levado a óbito em internação? (S/N): ";
            cin >> opc[0];
            if ((opc[0] == 'N' || opc[0] == 'n') and (valor[3]>0 and valor[8]>0))
            {
                cout <<"\nConfirmação de registro de paciente não internado levado a óbito!\n";
                valor[3]--; //em recuperação
                valor[8]--; //qtd de pacientes em recuperação sem internação
                valor[4]++; //óbito
            }

            if(opc[0] == 'S' || opc[0] == 's')
            {
                cout << "\n***** QUANTIDADE DE PACIENTES INTERNADOS *****\n* L - LEITO CLÍNICO                     -> "<< valor[5] <<" *\n* U - UNIDADE DE TRATAMENTO INTENSIVO   -> "<< valor[6] <<" *\n**********************************************\n";
                cout << "\nTipo de unidade de internação (L/U): ";
                cin >> opc[1];
                if ((opc[1] == 'L' || opc[1] == 'l') and (valor[5]>0 and valor[3]>0))
                {
                    cout << "\nConfirmação de registro de óbito de paciente internado em leito clínico!\n";
                    valor[3]--; //em recuperação
                    valor[4]++; //óbito
                    valor[5]--; //qtd pacientes internados leito
                }
                else if ((opc[1] == 'U' || opc[1] == 'u') and (valor[6]>0 and valor[3]>0))
                {
                    cout << "\nConfirmação de registro de óbito de paciente internado em UTI!\n";
                    valor[3]--; //em recuperação
                    valor[4]++; //obito
                    valor[6]--; //qtd pacientes internados uti
                }
                else
                {
                    cout <<"\nNão há nenhum paciente internado na unidade escolhida!\n";
                }
            }
            else
            {
                cout <<"\nNão há nenhum paciente em recuperação!\n";
            }

            break;

        case 6:
            cout << "\nBOLETIM EPIDEMIOLÓGICO PARCIAL (COVID-19)\n";
            cout << "Casos Confirmados..................: "<< valor[1] <<"\n";
            cout << "Pacientes em Recuperação...........: "<< valor[3] <<"\n";
            cout << "Pacientes Recuperados..............: "<< valor[7] <<"\n";
            cout << "Óbitos.............................: "<< valor[4] <<"\n";
            cout << "Taxa de Ocupação de Leitos Clínicos: "<<(valor[5]*100)/36.0<<" %"<<"\n";
            cout << "Taxa de Ocupação de UTIs...........: "<<(valor[6]*100)/18.0<<" %"<<"\n";
        }
    }
    while(n!=7);

    return 0;
}
