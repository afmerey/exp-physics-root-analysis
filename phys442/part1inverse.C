{
    #include "TMath.h"
    
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Inverse Square Law - Linear Plot", 900, 700);
    c1->SetGrid();

    
    TGraphErrors *rawGraph = new TGraphErrors("part1_inverse_square_data.txt", "%lg %lg %lg %lg");
    int nPoints = rawGraph->GetN();

    
    TGraphErrors *netGraph = new TGraphErrors();
    netGraph->SetTitle("V_{sensor}-V_{background} vs Measured Distance; Distance D (cm); V_{sensor}-V_{background} (V)");

    double v_bg = 0.11; 
    double d_offset = 5.5; 

    for (int i = 0; i < nPoints; i++) {
        double D, V, dD, dV;
        rawGraph->GetPoint(i, D, V);
        dD = rawGraph->GetErrorX(i);
        dV = rawGraph->GetErrorY(i);

        double v_net = V - v_bg;

        netGraph->SetPoint(i, D, v_net);
        netGraph->SetPointError(i, dD, dV);
    }

  
    netGraph->SetMarkerStyle(20);
    netGraph->SetMarkerColor(kBlue);
    netGraph->Draw("AP");

   
    TF1 *fitFunc = new TF1("fitFunc", "[0] / TMath::Power(x + [1], 2)", 5, 30);
    
  

    fitFunc->SetParameter(0, 500);
    fitFunc->FixParameter(1, d_offset); 
    
    fitFunc->SetLineColor(kRed);
    fitFunc->SetLineWidth(3);

    netGraph->Fit(fitFunc, "R");
}
