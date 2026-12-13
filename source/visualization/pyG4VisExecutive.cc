#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <G4VisExecutive.hh>

#include "typecast.hh"
#include "opaques.hh"

namespace py = pybind11;

namespace {
G4VisExecutive *visExecutiveInstance = nullptr;
}

void cleanup_G4VisExecutive()
{
   auto *instance = visExecutiveInstance;
   visExecutiveInstance = nullptr;
   delete instance;
}

void export_G4VisExecutive(py::module &m)
{
   py::class_<G4VisExecutive, G4VisManager, py::nodelete>(m, "G4VisExecutive")
      .def(
         py::init([](const G4String &verbosity) {
            visExecutiveInstance = new G4VisExecutive(verbosity);
            return visExecutiveInstance;
         }),
         py::arg("verbosity") = "warnings");
}
