{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();

   TGraphErrors *mygraph = new TGraphErrors("grafik1.txt");
   mygraph->SetTitle("Inner Ring (d_{10}): 1/#sqrt{V} vs sin(#theta_{1})");
   mygraph->SetMarkerStyle(20);
   mygraph->SetMarkerSize(1.2);
   mygraph->SetMarkerColor(kBlue + 2);

   mygraph->Draw("AP");
   mygraph->Print();

   mygraph->GetXaxis()->SetTitle("sin(#theta_{1})");
   mygraph->GetYaxis()->SetTitle("1/#sqrt{V} (V^{-1/2})");

   TF1 *fit1 = new TF1("fit1", "pol1");
   fit1->SetLineColor(kViolet);
   fit1->SetLineWidth(4);

   mygraph->Fit(fit1);

   double h     = 6.62607015e-34;
   double m_e   = 9.1093837015e-31;
   double e     = 1.602176634e-19;
   double sabit = h / (2.0 * TMath::Sqrt(2.0 * m_e * e));

   double p1     = fit1->GetParameter(1);
   double p1_err = fit1->GetParError(1);

   double d10_nm     = p1 * sabit * 1e9;
   double d10_err_nm = p1_err * sabit * 1e9;

   cout << "d_10 = " << d10_nm << " +/- " << d10_err_nm << " nm" << endl;
}