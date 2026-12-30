{
    TCanvas *c_final = new TCanvas("c_final", "Poisson Consistency Summary", 800, 600);
    c_final->SetGrid();

    const int n = 4;

    
    double x[n]  = {1.49, 16.37, 13.33, 135.7};
    double y[n]  = {1.09, 1.105, 1.12, 0.986};

    TGraphErrors *gr = new TGraphErrors(n, x, y);
    
    gr->SetTitle("Statistical Consistency Analysis;Mean (#mu);#sqrt{#mu} / #sigma");
    gr->SetMarkerStyle(21);
    gr->SetMarkerColor(kAzure+1);
    gr->SetMarkerSize(1.5);

    gr->GetYaxis()->SetRangeUser(0.6, 1.6);
    gr->Draw("AP");

    
    TLine *line = new TLine(0, 1, 150, 1);
    line->SetLineColor(kRed+1);
    line->SetLineStyle(7); 
    line->SetLineWidth(3);
    line->Draw();

    
    TF1 *hFit = new TF1("hFit", "pol0", 0, 150);
    hFit->SetLineColor(kGreen+2);
    hFit->SetLineWidth(2);
    gr->Fit(hFit, "RQ");

    
    TLegend *leg = new TLegend(0.55, 0.75, 0.88, 0.88);
    leg->AddEntry(gr, "Experimental Points", "pe");
    leg->AddEntry(line, "Poisson Expectation (y=1)", "l");
    leg->AddEntry(hFit, "Experimental Value (Fit)", "l");
    leg->Draw();

    gStyle->SetOptFit(111);
}
