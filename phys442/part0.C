{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();


   TGraphErrors *mygraph = new TGraphErrors("part0_data.txt");
   mygraph->SetTitle("Current - Voltage Graph for R_{300K}");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("Current (A)");
   mygraph->GetYaxis()->SetTitle("Voltage (mV)");


   mygraph->GetXaxis()->SetLimits(0, 0.45);
   mygraph->SetMinimum(0);
   mygraph->SetMaximum(200);

   TF1 *fitline = new TF1("fitline", "pol1", 0, 0.43);
   
   fitline->SetParameters(3.3, 450); 
   fitline->SetLineColor(kBlue);
   fitline->SetLineWidth(4);
   
   mygraph->Fit(fitline, "R");
}                                                                                                                                                                            
