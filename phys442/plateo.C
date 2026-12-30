{  
    TCanvas *c1 = new TCanvas("c1", "Operating Voltage", 1200, 800);
    c1->SetGrid(); /

  
    TGraphErrors *mygraph = new TGraphErrors("plateoregion.txt");
    
    
    mygraph->SetTitle("Counts vs. Applied Voltage;Applied Voltage (V);Counts");
    
    
    mygraph->SetMarkerStyle(20);        
    mygraph->SetMarkerSize(1.3);        
    mygraph->SetMarkerColor(kBlue);   
    mygraph->SetLineColor(kGreen);     
    mygraph->SetLineWidth(1);           

    
    mygraph->Draw("A*");

    
    mygraph->GetXaxis()->SetLimits(300, 550);
    mygraph->SetMinimum(-30);
    mygraph->SetMaximum(1700);

    c1->Update();
}
