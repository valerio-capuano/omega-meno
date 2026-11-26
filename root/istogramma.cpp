#include <iomanip>
#include <iostream>
#include <fstream>
#include <string>
#include <TF1.h>
#include <TCanvas.h>
#include <TFile.h>
#include <TMath.h>
#include <TH1I.h>
#include "TStyle.h"

using namespace std;

#define N 15632 //numero dati
#define SX 1200 //estremo sinistro di visualizzazione
#define DX 4000 //estremo destro di visualizzazione
#define in_name "../dati/dati_cinematica.txt"
#define out_name "../relazione/picco_massa_invariante.pdf"

void istogramma()
    {
        //dichiarazione variabili
        string dummy;
        Int_t i, j;
        Double_t temp, M, E, Px, Py, Pz, px, py, pz;
        Double_t m[7] = {938.272, 139.570, 139.570, 0.511, 0.511, 0.511, 0.511};

        //dichiarazione canvas
        TCanvas *cspectrum=new TCanvas("c", "Spettro", 800, 600);
        gStyle->SetOptStat(0); 
        gStyle->SetOptFit(111);

        //dichiarazione istogramma
        TH1D *hspectrum=new TH1D("h", "spettro di massa invariante", 125, SX, DX);
        TF1 *hfit;

        //lettura dati
        fstream in(in_name, ios::in);
        if(in.is_open())
            {
                getline(in, dummy);
                for(i=0; i<N; i++)
                    {
                        Px = 0.0;
                        Py = 0.0;
                        Pz = 0.0;
                        E = 0.0;
                        in>>temp>>temp>>temp;
                        for(j=0; j<7; j++)
                            {
                                in>>px>>py>>pz;
                                Px+=px;
                                Py+=py;
                                Pz+=pz;
                                E+=sqrt((m[j]*m[j])+(px*px)+(py*py)+(pz*pz));
                            }
                        M=sqrt((E*E)-(Px*Px)-(Py*Py)-(Pz*Pz));
                        hspectrum->Fill(M);
                    }
                in.close();
            }

        //fit
        hfit = new TF1("fit", "landau(0)+pol1(3)", SX, DX);
        hfit->SetLineColor(kGreen+4);
        hfit->SetParameter(0, 650);
        hfit->SetParameter(1, 1750);
        hfit->SetParameter(2, 80);
        hspectrum->Fit(hfit, "R", "", SX, DX);
        hspectrum->GetXaxis()->SetTitle("massa invariante (MeV)");
        hspectrum->GetYaxis()->SetTitle("conteggi");
        cspectrum->SaveAs(out_name);
    }