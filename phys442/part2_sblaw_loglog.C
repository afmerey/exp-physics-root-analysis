{
    #include "TMath.h"

   
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Stefan-Boltzmann Log-Log Plot", 1000, 700);
    c1->SetGrid();

   
    TGraphErrors *rawGraph = new TGraphErrors("part2_sb_data.txt", "%lg %lg %lg %lg");
    int nPoints = rawGraph->GetN();

    if (nPoints == 0) {
        printf("Hata: Veri dosyası okunamadı!\n");
    }

  
    TGraphErrors *logGraph = new TGraphErrors();
    logGraph->SetTitle("Stefan-Boltzmann Law: ln(V_{net}) vs ln(T)");

    
    for (int i = 0; i < nPoints; i++) {
        double T, V_net, dT, dV_net;
        
        rawGraph->GetPoint(i, T, V_net);
        dT = rawGraph->GetErrorX(i);
        dV_net = rawGraph->GetErrorY(i);

       
        double ln_T = TMath::Log(T);
        double ln_V = TMath::Log(V_net);

       
        double d_ln_T = dT / T;
        double d_ln_V = dV_net / V_net;

        logGraph->SetPoint(i, ln_T, ln_V);
        logGraph->SetPointError(i, d_ln_T, d_ln_V);
    }

  
    logGraph->GetXaxis()->SetTitle("ln(T [K])");
    logGraph->GetYaxis()->SetTitle("ln(V_{net} [V])");
    logGraph->SetMarkerStyle(4);
    logGraph->SetMarkerColor(kBlue-3);
    logGraph->SetLineColor(kGray+6);

    logGraph->Draw("AP");

    TF1 *fitLine = new TF1("fitLine", "pol1", 6.9, 7.5);
    fitLine->SetLineColor(kBlue);
    fitLine->SetLineWidth(3);

    fitLine->SetParameter(1, 4.0);

    logGraph->Fit(fitLine, "R");
}
