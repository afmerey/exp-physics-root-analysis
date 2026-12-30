{
    #include "TMath.h"
    
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Inverse Square Law", 900, 700);
    c1->SetGrid();

    
    TGraphErrors *rawGraph = new TGraphErrors("part1_inverse_square_data.txt", "%lg %lg %lg %lg");
    int nPoints = rawGraph->GetN();

    
    TGraphErrors *logGraph = new TGraphErrors();
    logGraph->SetTitle("Inverse Square Law Log-Log Plot; log(r_{true}); log(V_{net})");

    double v_bg = 0.11; 
    double d_offset = 5.5; 

    for (int i = 0; i < nPoints; i++) {
        double D, V, dD, dV;
        rawGraph->GetPoint(i, D, V);
        dD = rawGraph->GetErrorX(i);
        dV = rawGraph->GetErrorY(i);

        double r_true = D + d_offset;
        double v_net = V - v_bg;

  
        double ln_r = TMath::Log(r_true);
        double ln_V = TMath::Log(v_net);

      
        double d_ln_r = dD / r_true;
        double d_ln_V = dV / v_net;

        logGraph->SetPoint(i, ln_r, ln_V);
        logGraph->SetPointError(i, d_ln_r, d_ln_V);
    }


    logGraph->SetMarkerStyle(20);
    logGraph->Draw("AP");

  
    TF1 *fitFunc = new TF1("fitFunc", "[0]*x + [1]", 2.5, 3.5);
    fitFunc->SetParameters(-2.0, 5.0);

    logGraph->Fit(fitFunc, "R");
}
