{
   gStyle->SetOptFit(1111);
   TCanvas *c2 = new TCanvas("c2", "Canvas", 1400, 900);
   c2->SetGrid();

   TGraphErrors *mygraph = new TGraphErrors("grafik2.txt");
   mygraph->SetTitle("Outer Ring (d_{11}): 1/#sqrt{V} vs sin(#theta_{2})");
   mygraph->SetMarkerStyle(20);
   mygraph->SetMarkerSize(1.2);
   mygraph->SetMarkerColor(kGreen + 3);

   mygraph->Draw("AP");
   mygraph->Print();

   mygraph->GetXaxis()->SetTitle("sin(#theta_{2})");
   mygraph->GetYaxis()->SetTitle("1/#sqrt{V} (V^{-1/2})");

   TF1 *fit2 = new TF1("fit2", "pol1");
   fit2->SetLineColor(kViolet);
   fit2->SetLineWidth(4);

   mygraph->Fit(fit2);

 
   double h     = 6.62607015e-34;
   double m_e   = 9.1093837015e-31;
   double e     = 1.602176634e-19;
   double sabit = h / (2.0 * TMath::Sqrt(2.0 * m_e * e));

   double p1     = fit2->GetParameter(1);
   double p1_err = fit2->GetParError(1);

   double d11_nm     = p1 * sabit * 1e9;
   double d11_err_nm = p1_err * sabit * 1e9;

   cout << "d_11 = " << d11_nm << " +/- " << d11_err_nm << " nm" << endl;
}