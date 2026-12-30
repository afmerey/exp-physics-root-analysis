{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();


   TGraphErrors *mygraph = new TGraphErrors("tungsten_table.txt");
   mygraph->SetTitle("Temperature - R/R_{300K} Graph for T(R)");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("R/R_{300K} Ratio");
   mygraph->GetYaxis()->SetTitle("Temperature (K)");


   mygraph->GetXaxis()->SetLimits(0, 27);
   mygraph->SetMinimum(0);
   mygraph->SetMaximum(4000);

   TF1 *fitT = new TF1("fitT", "pol3", 0, 27);
   
   fitT->SetParameters(50, 258, -12, 0.7); 
   fitT->SetLineColor(kBlue);
   fitT->SetLineWidth(4);
   
   mygraph->Fit(fitT, "R");
}                                                                                                                                    
