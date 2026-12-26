# SPDX-License-Identifier: LGPL-2.1-or-later

disable_occt8_deprecation_warnings()

if(BUILD_FEM_VTK)
    add_definitions(-DFC_USE_VTK)

    # we may use VTK but do not have the python wrappers available
    if(BUILD_FEM_VTK_PYTHON)
        add_definitions(-DFC_USE_VTK_PYTHON)
    endif(BUILD_FEM_VTK_PYTHON)

endif(BUILD_FEM_VTK)


# suppress warnings from smesh
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_COMPILER_IS_CLANGXX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-overloaded-virtual")
endif()


# ************************************************************************************************
# ****** sub directories**************************************************************************
# ************************************************************************************************

add_subdirectory(App)

if(BUILD_GUI)
    add_subdirectory(Gui)
endif(BUILD_GUI)



# ************************************************************************************************
# ****** Python non Gui packages and modules *****************************************************
# ************************************************************************************************

SET(FemBaseModules_SRCS
    coding_conventions.md
    Init.py
    InitGui.py
    ObjectsFem.py
    TestFemApp.py
    CreateLabels.py
)

SET(FemCommands_SRCS
    femcommands/__init__.py
    femcommands/commands.py
    femcommands/manager.py
)

SET(FemExamples_SRCS
    femexamples/__init__.py
    femexamples/boxanalysis_base.py
    femexamples/boxanalysis_static.py
    femexamples/boxanalysis_frequency.py
    femexamples/buckling_platebuckling.py
    femexamples/buckling_lateraltorsionalbuckling.py
    femexamples/ccx_1D_fluid_network.py
    femexamples/ccx_axisymm_shaft.py
    femexamples/ccx_buckling_flexuralbuckling.py
    femexamples/ccx_cantilever_base_edge.py
    femexamples/ccx_cantilever_base_face.py
    femexamples/ccx_cantilever_base_solid.py
    femexamples/ccx_cantilever_beam_circle.py
    femexamples/ccx_cantilever_beam_pipe.py
    femexamples/ccx_cantilever_beam_rect.py
    femexamples/ccx_cantilever_ele_hexa20.py
    femexamples/ccx_cantilever_ele_quad4.py
    femexamples/ccx_cantilever_ele_quad8.py
    femexamples/ccx_cantilever_ele_tetra4.py
    femexamples/ccx_cantilever_ele_tria3.py
    femexamples/ccx_cantilever_ele_tria6.py
    femexamples/ccx_cantilever_ele_seg2.py
    femexamples/ccx_cantilever_ele_seg3.py
    femexamples/ccx_cantilever_faceload.py
    femexamples/ccx_cantilever_nodeload.py
    femexamples/ccx_cantilever_prescribeddisplacement.py
    femexamples/ccx_cavity_radiation.py
    femexamples/ccx_disc_cyclic_symm_centrif.py
    femexamples/ccx_radiation_benchmark.py
    femexamples/ccx_rigid_body.py
    femexamples/ccx_pipe_pressure_2D.py
    femexamples/ccx_plane_stress_plate.py
    femexamples/constraint_centrif.py
    femexamples/constraint_contact_shell_shell.py
    femexamples/constraint_contact_solid_solid.py
    femexamples/constraint_section_print.py
    femexamples/constraint_selfweight_cantilever.py
    femexamples/constraint_tie.py
    femexamples/constraint_transform_beam_hinged.py
    femexamples/constraint_transform_torque.py
    femexamples/examplesgui.py
    femexamples/elmer_nonguitutorial01_eigenvalue_of_elastic_beam.py
    femexamples/equation_deformation_spring_elmer.py
    femexamples/equation_electrostatics_capacitance_two_balls.py
    femexamples/equation_electrostatics_capacitance_two_balls_ccx.py
    femexamples/equation_electrostatics_electricforce_elmer_nongui6.py
    femexamples/equation_flow_elmer_2D.py
    femexamples/equation_flow_initial_elmer_2D.py
    femexamples/equation_flow_turbulent_elmer_2D.py
    femexamples/equation_flux_elmer.py
    femexamples/equation_magnetodynamics_elmer.py
    femexamples/equation_magnetodynamics_2D_elmer.py
    femexamples/equation_magnetostatics_2D_elmer.py
    femexamples/equation_staticcurrent_elmer.py
    femexamples/frequency_beamsimple.py
    femexamples/inductive_heating_axisymmetric.py
    femexamples/magnetic_shielding_2D.py
    femexamples/magnetization_3D.py
    femexamples/manager.py
    femexamples/material_multiple_bendingbeam_fiveboxes.py
    femexamples/material_multiple_bendingbeam_fivefaces.py
    femexamples/material_multiple_tensionrod_twoboxes.py
    femexamples/material_nl_platewithhole.py
    femexamples/mystran_plate.py
    femexamples/rc_wall_2d.py
    femexamples/spark_gap.py
    femexamples/square_pipe_end_twisted_edgeforces.py
    femexamples/square_pipe_end_twisted_nodeforces.py
    femexamples/thermomech_bimetal.py
    femexamples/truss_3d_cs_circle_ele_seg2.py
    femexamples/truss_3d_cs_circle_ele_seg3.py
    femexamples/gmsh_transfinite_manual.py
    femexamples/gmsh_transfinite_automation.py
    femexamples/gmsh_adaptive.py
)


SET(FemExampleMeshes_SRCS
    femexamples/meshes/__init__.py
    femexamples/meshes/generate_mesh.py
    femexamples/meshes/mesh_beamsimple_tetra10.py
    femexamples/meshes/mesh_boxanalysis_tetra10.py
    femexamples/meshes/mesh_boxes_2_vertikal_tetra10.py
    femexamples/meshes/mesh_buckling_ibeam_tria6.py
    femexamples/meshes/mesh_buckling_plate_tria6.py
    femexamples/meshes/mesh_canticcx_hexa20.py
    femexamples/meshes/mesh_canticcx_quad4.py
    femexamples/meshes/mesh_canticcx_quad8.py
    femexamples/meshes/mesh_canticcx_seg2.py
    femexamples/meshes/mesh_canticcx_seg3.py
    femexamples/meshes/mesh_canticcx_tetra10.py
    femexamples/meshes/mesh_canticcx_tria3.py
    femexamples/meshes/mesh_canticcx_tria6.py
    femexamples/meshes/mesh_capacitance_two_balls_tetra10.py
    femexamples/meshes/mesh_constraint_centrif_tetra10.py
    femexamples/meshes/mesh_constraint_tie_tetra10.py
    femexamples/meshes/mesh_contact_box_halfcylinder_tetra10.py
    femexamples/meshes/mesh_contact_tube_tube_tria3.py
    femexamples/meshes/mesh_eigenvalue_of_elastic_beam_tetra10.py
    femexamples/meshes/mesh_electricforce_elmer_nongui6_tetra10.py
    femexamples/meshes/mesh_flexural_buckling.py
    femexamples/meshes/mesh_multibodybeam_tetra10.py
    femexamples/meshes/mesh_multibodybeam_tria6.py
    femexamples/meshes/mesh_plate_mystran_quad4.py
    femexamples/meshes/mesh_platewithhole_tetra10.py
    femexamples/meshes/mesh_rc_wall_2d_tria6.py
    femexamples/meshes/mesh_section_print_tetra10.py
    femexamples/meshes/mesh_selfweight_cantilever_tetra10.py
    femexamples/meshes/mesh_square_pipe_end_twisted_tria6.py
    femexamples/meshes/mesh_thermomech_bimetal_tetra10.py
    femexamples/meshes/mesh_transform_beam_hinged_tetra10.py
    femexamples/meshes/mesh_transform_torque_tetra10.py
    femexamples/meshes/mesh_truss_crane_seg2.py
    femexamples/meshes/mesh_truss_crane_seg3.py
)

SET(FemInOut_SRCS
    feminout/__init__.py
    feminout/convert2TetGen.py
    feminout/exportNastranMesh.py
    feminout/importCcxDatResults.py
    feminout/importCcxFrdResults.py
    feminout/importFenicsMesh.py
    feminout/importInpMesh.py
    feminout/importMedResults.py
    feminout/importPyMesh.py
    feminout/importToolsFem.py
    feminout/importVTKResults.py
    feminout/importYamlJsonMesh.py
    feminout/importZ88Mesh.py
    feminout/importZ88O2Results.py
    feminout/readFenicsXDMF.py
    feminout/readFenicsXML.py
    feminout/writeFenicsXDMF.py
    feminout/writeFenicsXML.py
)

SET(FemMesh_SRCS
    femmesh/__init__.py
    femmesh/femmesh2mesh.py
    femmesh/gmshtools.py
    femmesh/meshsetsgetter.py
    femmesh/meshtools.py
    femmesh/netgentools.py
    femmesh/transfinitetools.py
    femmesh/adaptivetools.py
)

SET(FemObjects_SRCS
    femobjects/__init__.py
    femobjects/base_femelement.py
    femobjects/base_femmeshelement.py
    femobjects/base_fempythonobject.py
    femobjects/constant_vacuumpermittivity.py
    femobjects/constraint_bodyheatsource.py
    femobjects/constraint_centrif.py
    femobjects/constraint_currentdensity.py
    femobjects/constraint_electricchargedensity.py
    femobjects/constraint_electromagnetic.py
    femobjects/constraint_flowvelocity.py
    femobjects/constraint_initialflowvelocity.py
    femobjects/constraint_initialpressure.py
    femobjects/constraint_magnetization.py
    femobjects/constraint_sectionprint.py
    femobjects/constraint_selfweight.py
    femobjects/constraint_tie.py
    femobjects/element_fluid1D.py
    femobjects/element_geometry1D.py
    femobjects/element_geometry2D.py
    femobjects/element_geometry_laminate.py
    femobjects/element_rotation1D.py
    femobjects/material_common.py
    femobjects/material_mechanicalnonlinear.py
    femobjects/material_reinforced.py
    femobjects/mesh_boundarylayer.py
    femobjects/mesh_gmsh.py
    femobjects/mesh_group.py
    femobjects/mesh_netgen.py
    femobjects/mesh_region.py
    femobjects/mesh_distance.py
    femobjects/mesh_manipulate.py
    femobjects/mesh_advanced.py
    femobjects/mesh_shape.py
    femobjects/mesh_tfcurve.py
    femobjects/mesh_tfsurface.py
    femobjects/mesh_tfvolume.py
    femobjects/mesh_result.py
    femobjects/result_mechanical.py
    femobjects/solver_calculix.py
    femobjects/solver_ccxtools.py
    femobjects/solver_codeaster.py
    femobjects/solver_elmer.py
    femobjects/solver_z88.py
)

if(BUILD_FEM_VTK_PYTHON)
    list(APPEND FemObjects_SRCS
        femobjects/base_fempostextractors.py
        femobjects/base_fempostvisualizations.py
        femobjects/post_glyphfilter.py
        femobjects/post_extract1D.py
        femobjects/post_extract2D.py
        femobjects/post_histogram.py
        femobjects/post_lineplot.py
        femobjects/post_table.py
    )
endif(BUILD_FEM_VTK_PYTHON)

SET(FemResult_SRCS
    femresult/__init__.py
    femresult/resulttools.py
)

SET(FemSolver_SRCS
    femsolver/__init__.py
    femsolver/equationbase.py
    femsolver/report.py
    femsolver/reportdialog.py
    femsolver/run.py
    femsolver/settings.py
    femsolver/signal.py
    femsolver/solver_taskpanel.py
    femsolver/solverbase.py
    femsolver/task.py
    femsolver/writerbase.py
)

SET(FemSolverCalculix_SRCS
    femsolver/calculix/__init__.py
    femsolver/calculix/calculixtools.py
    femsolver/calculix/calculixutils.py
    femsolver/calculix/write_constraint_bodyheatsource.py
    femsolver/calculix/write_constraint_centrif.py
    femsolver/calculix/write_constraint_contact.py
    femsolver/calculix/write_constraint_displacement.py
    femsolver/calculix/write_constraint_electricchargedensity.py
    femsolver/calculix/write_constraint_electrostatic.py
    femsolver/calculix/write_constraint_fixed.py
    femsolver/calculix/write_constraint_fluidsection.py
    femsolver/calculix/write_constraint_force.py
    femsolver/calculix/write_constraint_heatflux.py
    femsolver/calculix/write_constraint_initialtemperature.py
    femsolver/calculix/write_constraint_finaltemperature.py
    femsolver/calculix/write_constraint_planerotation.py
    femsolver/calculix/write_constraint_pressure.py
    femsolver/calculix/write_constraint_rigidbody.py
    femsolver/calculix/write_constraint_rigidbody_step.py
    femsolver/calculix/write_constraint_sectionprint.py
    femsolver/calculix/write_constraint_selfweight.py
    femsolver/calculix/write_constraint_temperature.py
    femsolver/calculix/write_constraint_tie.py
    femsolver/calculix/write_constraint_transform.py
    femsolver/calculix/write_femelement_geometry.py
    femsolver/calculix/write_femelement_material.py
    femsolver/calculix/write_femelement_matgeosets.py
    femsolver/calculix/write_amplitude.py
    femsolver/calculix/write_footer.py
    femsolver/calculix/write_mesh.py
    femsolver/calculix/write_step_equation.py
    femsolver/calculix/write_step_output.py
    femsolver/calculix/writer.py
)

SET(FemSolverCodeAster_SRCS
    femsolver/codeaster/__init__.py
    femsolver/codeaster/add_con_fixed.py
    femsolver/codeaster/add_con_displacement.py
    femsolver/codeaster/add_con_force.py
    femsolver/codeaster/add_femelement_geometry.py
    femsolver/codeaster/add_femelement_material.py
    femsolver/codeaster/add_mesh.py
    femsolver/codeaster/codeastertools.py
    femsolver/codeaster/writer.py
    femsolver/codeaster/codeasterutils.py
)

SET(FemSolverCodeAsterEquations_SRCS
    femsolver/codeaster/equations/__init__.py
    femsolver/codeaster/equations/elasticity.py
    femsolver/codeaster/equations/elasticity_writer.py
)

SET(FemSolverElmer_SRCS
    femsolver/elmer/__init__.py
    femsolver/elmer/sifio.py
    femsolver/elmer/writer.py
    femsolver/elmer/elmertools.py
)

SET(FemSolverElmerEquations_SRCS
    femsolver/elmer/equations/__init__.py
    femsolver/elmer/equations/deformation.py
    femsolver/elmer/equations/deformation_writer.py
    femsolver/elmer/equations/elasticity.py
    femsolver/elmer/equations/elasticity_writer.py
    femsolver/elmer/equations/electricforce.py
    femsolver/elmer/equations/electricforce_writer.py
    femsolver/elmer/equations/electrostatic.py
    femsolver/elmer/equations/electrostatic_writer.py
    femsolver/elmer/equations/equation.py
    femsolver/elmer/equations/flow.py
    femsolver/elmer/equations/flow_writer.py
    femsolver/elmer/equations/flux.py
    femsolver/elmer/equations/flux_writer.py
    femsolver/elmer/equations/heat.py
    femsolver/elmer/equations/heat_writer.py
    femsolver/elmer/equations/linear.py
    femsolver/elmer/equations/magnetodynamic.py
    femsolver/elmer/equations/magnetodynamic_writer.py
    femsolver/elmer/equations/magnetodynamic2D.py
    femsolver/elmer/equations/magnetodynamic2D_writer.py
    femsolver/elmer/equations/nonlinear.py
    femsolver/elmer/equations/staticcurrent.py
    femsolver/elmer/equations/staticcurrent_writer.py
)

SET(FemSolverFenics_SRCS
    femsolver/fenics/__init__.py
    femsolver/fenics/fenics_tools.py
)

SET(FemSolverMystran_SRCS
    femsolver/mystran/__init__.py
    femsolver/mystran/add_con_fixed.py
    femsolver/mystran/add_con_force.py
    femsolver/mystran/add_femelement_geometry.py
    femsolver/mystran/add_femelement_material.py
    femsolver/mystran/add_mesh.py
    femsolver/mystran/add_solver_control.py
    femsolver/mystran/solver.py
    femsolver/mystran/tasks.py
    femsolver/mystran/writer.py
)

SET(FemSolverZ88_SRCS
    femsolver/z88/__init__.py
    femsolver/z88/write_constraint_displacement.py
    femsolver/z88/write_constraint_fixed.py
    femsolver/z88/write_constraint_force.py
    femsolver/z88/write_constraint_pressure.py
    femsolver/z88/write_element1D.py
    femsolver/z88/write_element2D.py
    femsolver/z88/write_material.py
    femsolver/z88/write_sectionprint.py
    femsolver/z88/writer.py
    femsolver/z88/writer_list.py
    femsolver/z88/z88tools.py
    femsolver/z88/z88utils.py
)

SET(FemTests_SRCS
    femtest/__init__.py
    femtest/test_commands.sh
    femtest/test_information.md
)

SET(FemTestsFunction_SRCS
    femtest/function_tests/__init__.py
    femtest/function_tests/test_support_utils.py
)

SET(FemTestsApp_SRCS
    femtest/app/__init__.py
    femtest/app/support_utils.py
    femtest/app/test_ccxtools.py
    femtest/app/test_common.py
    femtest/app/test_femimport.py
    femtest/app/test_material.py
    femtest/app/test_mesh.py
    femtest/app/test_object.py
    femtest/app/test_open.py
    femtest/app/test_result.py
    femtest/app/test_security.py
    femtest/app/test_solver_codeaster.py
    femtest/app/test_solver_elmer.py
    femtest/app/test_solver_mystran.py
    femtest/app/test_solver_z88.py
    femtest/app/test_gmsh.py
)

SET(FemTestsFiles_SRCS
    femtest/data/__init__.py
)

SET(FemTestsCcx_SRCS
    femtest/data/calculix/__init__.py
    femtest/data/calculix/box_frequency.inp
    femtest/data/calculix/box_frequency.dat
    femtest/data/calculix/box_frequency.frd
    femtest/data/calculix/box_frequency_expected_values
    femtest/data/calculix/box_frequency.FCStd
    femtest/data/calculix/box_static.inp
    femtest/data/calculix/box_static.dat
    femtest/data/calculix/box_static.frd
    femtest/data/calculix/box_static_expected_values
    femtest/data/calculix/box_static.FCStd
    femtest/data/calculix/box.FCStd
    femtest/data/calculix/ccx_buckling_flexuralbuckling.dat
    femtest/data/calculix/ccx_buckling_flexuralbuckling.inp
    femtest/data/calculix/ccx_cantilever_beam_circle.inp
    femtest/data/calculix/ccx_cantilever_beam_pipe.inp
    femtest/data/calculix/ccx_cantilever_beam_rect.inp
    femtest/data/calculix/ccx_cantilever_ele_hexa20.inp
    femtest/data/calculix/ccx_cantilever_ele_quad4.inp
    femtest/data/calculix/ccx_cantilever_ele_quad8.inp
    femtest/data/calculix/ccx_cantilever_ele_seg2.inp
    femtest/data/calculix/ccx_cantilever_ele_seg3.inp
    femtest/data/calculix/ccx_cantilever_ele_tria3.inp
    femtest/data/calculix/ccx_cantilever_ele_tria6.inp
    femtest/data/calculix/ccx_cantilever_faceload.inp
    femtest/data/calculix/ccx_cantilever_nodeload.inp
    femtest/data/calculix/ccx_cantilever_prescribeddisplacement.inp
    femtest/data/calculix/constraint_centrif.inp
    femtest/data/calculix/constraint_contact_shell_shell.FCStd
    femtest/data/calculix/constraint_contact_shell_shell.inp
    femtest/data/calculix/constraint_contact_solid_solid.FCStd
    femtest/data/calculix/constraint_contact_solid_solid.inp
    femtest/data/calculix/constraint_sectionprint.inp
    femtest/data/calculix/constraint_selfweight_cantilever.inp
    femtest/data/calculix/constraint_tie.inp
    femtest/data/calculix/constraint_transform_beam_hinged.inp
    femtest/data/calculix/constraint_transform_torque.inp
    femtest/data/calculix/frequency_beamsimple.inp
    femtest/data/calculix/material_multiple_bendingbeam_fiveboxes.inp
    femtest/data/calculix/material_multiple_bendingbeam_fivefaces.inp
    femtest/data/calculix/material_multiple_tensionrod_twoboxes.inp
    femtest/data/calculix/material_nonlinear.inp
    femtest/data/calculix/square_pipe_end_twisted_edgeforces.inp
    femtest/data/calculix/square_pipe_end_twisted_nodeforces.inp
    femtest/data/calculix/thermomech_bimetal.inp
)

SET(FemTestsCodeAster_SRCS
    femtest/data/codeaster/__init__.py
    femtest/data/codeaster/plate-ORD1.med
    femtest/data/codeaster/test.export
    femtest/data/codeaster/testplate.comm
)

SET(FemTestsElmer_SRCS
    femtest/data/elmer/__init__.py
    femtest/data/elmer/box_static_0_mm.sif
    femtest/data/elmer/ccxcantilever_faceload_0_mm.sif
    femtest/data/elmer/ccxcantilever_faceload_1_si.sif
    femtest/data/elmer/ccxcantilever_nodeload_0_mm.sif
    femtest/data/elmer/ccxcantilever_prescribeddisplacement_0_mm.sif
    femtest/data/elmer/group_mesh.geo
    femtest/data/elmer/ELMERSOLVER_STARTINFO
)

SET(FemTestsMesh_SRCS
    femtest/data/mesh/__init__.py
    femtest/data/mesh/tetra10_mesh.inp
    femtest/data/mesh/tetra10_mesh.unv
    femtest/data/mesh/tetra10_mesh.vtk
    femtest/data/mesh/tetra10_mesh.yml
    femtest/data/mesh/tetra10_mesh.z88
)

SET(FemTestsGMSH_SRCS
    femtest/data/gmsh/Hexagon_4_Sided_Surface_Recombined.vtk
    femtest/data/gmsh/Hexagon_4_Sided_Non_symmetric_Surface_Recombined.vtk
    femtest/data/gmsh/Hexagon_3_Sided_Surface_Recombined.vtk
    femtest/data/gmsh/Hexagon_3_Sided_Non_symmetric_Surface_Recombined.vtk
    femtest/data/gmsh/Quad_Surface_Recombined_Bumped.vtk
    femtest/data/gmsh/Quad_Surface_Recombined.vtk
    femtest/data/gmsh/Quad_Surface.vtk
    femtest/data/gmsh/Quad_3D_Curved_Surface_Recombined_Guided.vtk
    femtest/data/gmsh/Quad_Curved_Surface_Recombined_Guided.vtk
    femtest/data/gmsh/Quad_Distorted_Surface_Recombined_Guided.vtk
    femtest/data/gmsh/Triangle_Surface_Recombined_Unequal_Oriented.vtk
    femtest/data/gmsh/Triangle_Surface_Recombined_Unequal_Guided.vtk
    femtest/data/gmsh/Triangle_Surface_Recombined_Orientated.vtk
    femtest/data/gmsh/Triangle_Surface_Recombined_Bumped.vtk
    femtest/data/gmsh/Triangle_Surface_Recombined.vtk
    femtest/data/gmsh/Triangle_Surface.vtk
    femtest/data/gmsh/Triangle_Strip_Oriented_Guided_Automated.vtk
    femtest/data/gmsh/Triangle_Surface_Guided_Opposing_Automated.vtk
    femtest/data/gmsh/Triangle_Surface_Guided_Automated.vtk
    femtest/data/gmsh/Triangle_Surface_Automated.vtk
    femtest/data/gmsh/Triangle_Strip_Oriented_Automated.vtk
    femtest/data/gmsh/Triangle_Strip_Guided_Automated.vtk
    femtest/data/gmsh/Triangle_Strip_Automated.vtk
    femtest/data/gmsh/Cube_Volume_Curved_Recombined_Bumped.vtk
    femtest/data/gmsh/Wedge_Volume_Recombined_Bumped.vtk
    femtest/data/gmsh/Wedge_Volume_Curved_Recombined_Bumped.vtk
    femtest/data/gmsh/Cube_Volume_Recombined_Bumped.vtk
    femtest/data/gmsh/Cube_Volume_Recombined.vtk
    femtest/data/gmsh/Cube_Volume.vtk
    femtest/data/gmsh/Wedge_Volume_Recombined.vtk
    femtest/data/gmsh/Wedge_Volume_Mixed.vtk
    femtest/data/gmsh/Wedge_Volume_Mixed_Prisms.vtu
    femtest/data/gmsh/Wedge_Volume.vtk
    femtest/data/gmsh/Multiface_Surface_Oriented_Bumped.vtk
    femtest/data/gmsh/Multiface_Surface_Oriented.vtk
    femtest/data/gmsh/Multiface_Surface.vtk
    femtest/data/gmsh/Quad_Strip_Surface_Automated.vtk
    femtest/data/gmsh/Quad_Strip_Surface_Double_Oriented_Bumped_Automated.vtk
    femtest/data/gmsh/Quad_Strip_Surface_Oriented_Automated.vtk
    femtest/data/gmsh/Quad_Strip_Surface_Oriented_Bumped_Automated.vtk
    femtest/data/gmsh/Quad_Surface_Automated.vtk
    femtest/data/gmsh/Wedge_Volume_Automated.vtk
    femtest/data/gmsh/Wedge_Volume_Oriented_Automated.vtk
    femtest/data/gmsh/Wedge_Volume_Oriented_Bumped_Automated.vtk
    femtest/data/gmsh/Adaptive_Initial_Analysis.vtk
    femtest/data/gmsh/Adaptive_Refined_Analysis.vtk
)


SET(FemTestsMystran_SRCS
    femtest/data/mystran/__init__.py
    femtest/data/mystran/ccx_cantilever_ele_quad4.bdf
    femtest/data/mystran/ccx_cantilever_ele_seg2.bdf
    femtest/data/mystran/ccx_cantilever_ele_tria3.bdf
    femtest/data/mystran/ccx_cantilever_faceload.bdf
    femtest/data/mystran/ccx_cantilever_nodeload.bdf
    femtest/data/mystran/mystran_plate.bdf
)

SET(FemTestsOpen_SRCS
    femtest/data/open/__init__.py
    femtest/data/open/all_objects_de9b3fb438.FCStd
)

SET(FemTestsZ88Main_SRCS
    femtest/data/z88/__init__.py
)

SET(FemTestsZ88CcxcantiEleHex20_SRCS
    femtest/data/z88/ccx_cantilever_ele_hexa20/FemMaterial.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88.dyn
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88elp.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88i1.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88i2.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88i5.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88int.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88man.txt
    femtest/data/z88/ccx_cantilever_ele_hexa20/z88mat.txt
)

SET(FemTestsZ88CcxcantiEleTria6_SRCS
    femtest/data/z88/ccx_cantilever_ele_tria6/MechanicalMaterial.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88.dyn
    femtest/data/z88/ccx_cantilever_ele_tria6/z88elp.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88i1.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88i2.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88i5.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88int.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88man.txt
    femtest/data/z88/ccx_cantilever_ele_tria6/z88mat.txt
)

SET(FemTestsZ88Ccxcantifl_SRCS
    femtest/data/z88/ccx_cantilever_faceload/FemMaterial.txt
    femtest/data/z88/ccx_cantilever_faceload/z88.dyn
    femtest/data/z88/ccx_cantilever_faceload/z88elp.txt
    femtest/data/z88/ccx_cantilever_faceload/z88i1.txt
    femtest/data/z88/ccx_cantilever_faceload/z88i2.txt
    femtest/data/z88/ccx_cantilever_faceload/z88i5.txt
    femtest/data/z88/ccx_cantilever_faceload/z88int.txt
    femtest/data/z88/ccx_cantilever_faceload/z88man.txt
    femtest/data/z88/ccx_cantilever_faceload/z88mat.txt
)

SET(FemTestsZ88Ccxcantinl_SRCS
    femtest/data/z88/ccx_cantilever_nodeload/FemMaterial.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88.dyn
    femtest/data/z88/ccx_cantilever_nodeload/z88elp.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88i1.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88i2.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88i5.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88int.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88man.txt
    femtest/data/z88/ccx_cantilever_nodeload/z88mat.txt
)

SET(FemTools_SRCS
    femtools/__init__.py
    femtools/ccxtools.py
    femtools/checksanalysis.py
    femtools/constants.py
    femtools/errors.py
    femtools/femutils.py
    femtools/geomtools.py
    femtools/membertools.py
    femtools/migrate_app.py
    femtools/objecttools.py
    femtools/tokrules.py
)

SET(FemAllScripts
    ${FemBaseModules_SRCS}
    ${FemCommands_SRCS}
    ${FemExamples_SRCS}
    ${FemExampleMeshes_SRCS}
    ${FemInOut_SRCS}
    ${FemMesh_SRCS}
    ${FemObjects_SRCS}
    ${FemResult_SRCS}
    ${FemSolver_SRCS}
    ${FemSolverCalculix_SRCS}
    ${FemSolverCodeAster_SRCS}
    ${FemSolverCodeAsterEquations_SRCS}
    ${FemSolverElmer_SRCS}
    ${FemSolverElmerEquations_SRCS}
    ${FemSolverFenics_SRCS}
    ${FemSolverMystran_SRCS}
    ${FemSolverZ88_SRCS}
    ${FemTests_SRCS}
    ${FemTestsFunction_SRCS}
    ${FemTestsApp_SRCS}
    ${FemTestsFiles_SRCS}
    ${FemTestsCcx_SRCS}
    ${FemTestsCodeAster_SRCS}
    ${FemTestsElmer_SRCS}
    ${FemTestsMesh_SRCS}
    ${FemTestsGMSH_SRCS}
    ${FemTestsMystran_SRCS}
    ${FemTestsOpen_SRCS}
    ${FemTestsZ88Main_SRCS}
    ${FemTestsZ88Ccxcantifl_SRCS}
    ${FemTestsZ88CcxcantiEleHex20_SRCS}
    ${FemTestsZ88CcxcantiEleTria6_SRCS}
    ${FemTestsZ88Ccxcantinl_SRCS}
    ${FemTools_SRCS}
)


ADD_CUSTOM_TARGET(FemScriptsTarget ALL
    SOURCES ${FemAllScripts}
)
fc_copy_sources(FemScriptsTarget "${CMAKE_BINARY_DIR}/Mod/Fem" ${FemAllScripts})


# install directories for Python packages (for make install)
INSTALL(FILES ${FemBaseModules_SRCS} DESTINATION Mod/Fem)
INSTALL(FILES ${FemCommands_SRCS} DESTINATION Mod/Fem/femcommands)
INSTALL(FILES ${FemExamples_SRCS} DESTINATION Mod/Fem/femexamples)
INSTALL(FILES ${FemExampleMeshes_SRCS} DESTINATION Mod/Fem/femexamples/meshes)
INSTALL(FILES ${FemInOut_SRCS} DESTINATION Mod/Fem/feminout)
INSTALL(FILES ${FemMesh_SRCS} DESTINATION Mod/Fem/femmesh)
INSTALL(FILES ${FemObjects_SRCS} DESTINATION Mod/Fem/femobjects)
INSTALL(FILES ${FemResult_SRCS} DESTINATION Mod/Fem/femresult)
INSTALL(FILES ${FemSolver_SRCS} DESTINATION Mod/Fem/femsolver)
INSTALL(FILES ${FemSolverCalculix_SRCS} DESTINATION Mod/Fem/femsolver/calculix)
INSTALL(FILES ${FemSolverCodeAster_SRCS} DESTINATION Mod/Fem/femsolver/codeaster)
INSTALL(FILES ${FemSolverCodeAsterEquations_SRCS} DESTINATION Mod/Fem/femsolver/codeaster/equations)
INSTALL(FILES ${FemSolverElmer_SRCS} DESTINATION Mod/Fem/femsolver/elmer)
INSTALL(FILES ${FemSolverElmerEquations_SRCS} DESTINATION Mod/Fem/femsolver/elmer/equations)
INSTALL(FILES ${FemSolverFenics_SRCS} DESTINATION Mod/Fem/femsolver/fenics)
INSTALL(FILES ${FemSolverMystran_SRCS} DESTINATION Mod/Fem/femsolver/mystran)
INSTALL(FILES ${FemSolverZ88_SRCS} DESTINATION Mod/Fem/femsolver/z88)
INSTALL(FILES ${FemTests_SRCS} DESTINATION Mod/Fem/femtest)
INSTALL(FILES ${FemTestsFunction_SRCS} DESTINATION Mod/Fem/femtest/function_tests)
INSTALL(FILES ${FemTestsApp_SRCS} DESTINATION Mod/Fem/femtest/app)
INSTALL(FILES ${FemTestsFiles_SRCS} DESTINATION Mod/Fem/femtest/data)
INSTALL(FILES ${FemTestsCcx_SRCS} DESTINATION Mod/Fem/femtest/data/calculix)
INSTALL(FILES ${FemTestsCodeAster_SRCS} DESTINATION Mod/Fem/femtest/data/codeaster)
INSTALL(FILES ${FemTestsElmer_SRCS} DESTINATION Mod/Fem/femtest/data/elmer)
INSTALL(FILES ${FemTestsMesh_SRCS} DESTINATION Mod/Fem/femtest/data/mesh)
INSTALL(FILES ${FemTestsMystran_SRCS} DESTINATION Mod/Fem/femtest/data/mystran)
INSTALL(FILES ${FemTestsOpen_SRCS} DESTINATION Mod/Fem/femtest/data/open)
INSTALL(FILES ${FemTestsZ88Main_SRCS} DESTINATION Mod/Fem/femtest/data/z88)
INSTALL(FILES ${FemTestsZ88CcxcantiEleHex20_SRCS} DESTINATION Mod/Fem/femtest/data/z88/ccx_cantilever_ele_hexa20)
INSTALL(FILES ${FemTestsZ88CcxcantiEleTria6_SRCS} DESTINATION Mod/Fem/femtest/data/z88/ccx_cantilever_ele_tria6)
INSTALL(FILES ${FemTestsZ88Ccxcantifl_SRCS} DESTINATION Mod/Fem/femtest/data/z88/ccx_cantilever_faceload)
INSTALL(FILES ${FemTestsZ88Ccxcantinl_SRCS} DESTINATION Mod/Fem/femtest/data/z88/ccx_cantilever_nodeload)
INSTALL(FILES ${FemTestsGMSH_SRCS} DESTINATION Mod/Fem/femtest/data/gmsh)
INSTALL(FILES ${FemTools_SRCS} DESTINATION Mod/Fem/femtools)



# ************************************************************************************************
# ****** Python Gui packages and modules *********************************************************
# ************************************************************************************************

SET(FemGuiBaseModules_SRCS
    TestFemGui.py
)

SET(FemGuiObjects_SRCS
    femguiobjects/__init__.py
    femguiobjects/readme.md
)

SET(FemGuiTaskPanels_SRCS
    femtaskpanels/__init__.py
    femtaskpanels/base_femtaskpanel.py
    femtaskpanels/base_femlogtaskpanel.py
    femtaskpanels/base_fempostpanel.py
    femtaskpanels/base_fempreviewpanel.py
    femtaskpanels/task_constraint_bodyheatsource.py
    femtaskpanels/task_constraint_centrif.py
    femtaskpanels/task_constraint_currentdensity.py
    femtaskpanels/task_constraint_electricchargedensity.py
    femtaskpanels/task_constraint_electromagnetic.py
    femtaskpanels/task_constraint_flowvelocity.py
    femtaskpanels/task_constraint_initialflowvelocity.py
    femtaskpanels/task_constraint_initialpressure.py
    femtaskpanels/task_constraint_magnetization.py
    femtaskpanels/task_constraint_sectionprint.py
    femtaskpanels/task_constraint_tie.py
    femtaskpanels/task_element_fluid1D.py
    femtaskpanels/task_element_geometry1D.py
    femtaskpanels/task_element_geometry2D.py
    femtaskpanels/task_element_geometry_laminate.py
    femtaskpanels/task_element_rotation1D.py
    femtaskpanels/task_material_common.py
    femtaskpanels/task_material_reinforced.py
    femtaskpanels/task_mesh_boundarylayer.py
    femtaskpanels/task_mesh_gmsh.py
    femtaskpanels/task_mesh_group.py
    femtaskpanels/task_mesh_region.py
    femtaskpanels/task_mesh_distance.py
    femtaskpanels/task_mesh_manipulate.py
    femtaskpanels/task_mesh_advanced.py
    femtaskpanels/task_mesh_shape.py
    femtaskpanels/task_mesh_tfcurve.py
    femtaskpanels/task_mesh_tfsurface.py
    femtaskpanels/task_mesh_tfvolume.py
    femtaskpanels/task_mesh_netgen.py
    femtaskpanels/task_result_mechanical.py
    femtaskpanels/task_solver_calculix.py
    femtaskpanels/task_solver_ccxtools.py
    femtaskpanels/task_solver_codeaster.py
    femtaskpanels/task_solver_elmer.py
    femtaskpanels/task_solver_z88.py
)

if(BUILD_FEM_VTK_PYTHON)
    list(APPEND FemGuiTaskPanels_SRCS
        femtaskpanels/task_post_glyphfilter.py
        femtaskpanels/task_post_histogram.py
        femtaskpanels/task_post_lineplot.py
        femtaskpanels/task_post_table.py
        femtaskpanels/task_post_extractor.py
    )
endif(BUILD_FEM_VTK_PYTHON)

SET(FemGuiTests_SRCS
    femtest/gui/__init__.py
    femtest/gui/test_material_task_panel.py
    femtest/gui/test_open.py
)

SET(FemGuiUtils_SRCS
    femguiutils/__init__.py
    femguiutils/disambiguate_solid_selection.py
    femguiutils/migrate_gui.py
    femguiutils/selection_widgets.py
)

if(BUILD_FEM_VTK_PYTHON)
    list(APPEND FemGuiUtils_SRCS
        femguiutils/vtk_module_compatibility_check.py
        femguiutils/vtk_module_handling.py
        femguiutils/vtk_table_view.py
        femguiutils/data_extraction.py
        femguiutils/extract_link_view.py
        femguiutils/post_visualization.py
    )
endif(BUILD_FEM_VTK_PYTHON)

SET(FemGuiViewProvider_SRCS
    femviewprovider/__init__.py
    femviewprovider/view_base_femconstraint.py
    femviewprovider/view_base_femelement.py
    femviewprovider/view_base_femmaterial.py
    femviewprovider/view_base_femmeshelement.py
    femviewprovider/view_base_femobject.py
    femviewprovider/view_constant_vacuumpermittivity.py
    femviewprovider/view_constraint_bodyheatsource.py
    femviewprovider/view_constraint_centrif.py
    femviewprovider/view_constraint_currentdensity.py
    femviewprovider/view_constraint_electricchargedensity.py
    femviewprovider/view_constraint_electromagnetic.py
    femviewprovider/view_constraint_flowvelocity.py
    femviewprovider/view_constraint_initialflowvelocity.py
    femviewprovider/view_constraint_initialpressure.py
    femviewprovider/view_constraint_magnetization.py
    femviewprovider/view_constraint_sectionprint.py
    femviewprovider/view_constraint_selfweight.py
    femviewprovider/view_constraint_tie.py
    femviewprovider/view_element_fluid1D.py
    femviewprovider/view_element_geometry1D.py
    femviewprovider/view_element_geometry2D.py
    femviewprovider/view_element_geometry_laminate.py
    femviewprovider/view_element_rotation1D.py
    femviewprovider/view_material_common.py
    femviewprovider/view_material_mechanicalnonlinear.py
    femviewprovider/view_material_reinforced.py
    femviewprovider/view_mesh_boundarylayer.py
    femviewprovider/view_mesh_gmsh.py
    femviewprovider/view_mesh_group.py
    femviewprovider/view_mesh_netgen.py
    femviewprovider/view_mesh_region.py
    femviewprovider/view_mesh_distance.py
    femviewprovider/view_mesh_manipulate.py
    femviewprovider/view_mesh_advanced.py
    femviewprovider/view_mesh_shape.py
    femviewprovider/view_mesh_tfcurve.py
    femviewprovider/view_mesh_tfsurface.py
    femviewprovider/view_mesh_tfvolume.py
    femviewprovider/view_mesh_result.py
    femviewprovider/view_result_mechanical.py
    femviewprovider/view_solver_calculix.py
    femviewprovider/view_solver_ccxtools.py
    femviewprovider/view_solver_codeaster.py
    femviewprovider/view_solver_elmer.py
    femviewprovider/view_solver_z88.py
)

if(BUILD_FEM_VTK_PYTHON)
    list(APPEND FemGuiViewProvider_SRCS
        femviewprovider/view_base_fempostextractors.py
        femviewprovider/view_base_fempostvisualization.py
        femviewprovider/view_post_glyphfilter.py
        femviewprovider/view_post_histogram.py
        femviewprovider/view_post_lineplot.py
        femviewprovider/view_post_table.py
    )
endif(BUILD_FEM_VTK_PYTHON)

SET(FemGuiPreferencePages_SRCS
    fempreferencepages/__init__.py
    fempreferencepages/dlg_settings_netgen.py
)

SET(FemAllGuiScripts
    ${FemGuiBaseModules_SRCS}
    ${FemGuiObjects_SRCS}
    ${FemGuiTaskPanels_SRCS}
    ${FemGuiTests_SRCS}
    ${FemGuiUtils_SRCS}
    ${FemGuiViewProvider_SRCS}
    ${FemGuiPreferencePages_SRCS}
)

if(BUILD_GUI)
    ADD_CUSTOM_TARGET(FemGuiScriptsTarget ALL
        SOURCES ${FemAllGuiScripts}
    )
    fc_copy_sources(FemGuiScriptsTarget "${CMAKE_BINARY_DIR}/Mod/Fem" ${FemAllGuiScripts})


    # install directories for Python packages (for make install)
    INSTALL(FILES ${FemGuiBaseModules_SRCS} DESTINATION Mod/Fem/)
    INSTALL(FILES ${FemGuiObjects_SRCS} DESTINATION Mod/Fem/femguiobjects/)
    INSTALL(FILES ${FemGuiTaskPanels_SRCS} DESTINATION Mod/Fem/femtaskpanels/)
    INSTALL(FILES ${FemGuiTests_SRCS} DESTINATION Mod/Fem/femtest/gui/)
    INSTALL(FILES ${FemGuiUtils_SRCS} DESTINATION Mod/Fem/femguiutils/)
    INSTALL(FILES ${FemGuiViewProvider_SRCS} DESTINATION Mod/Fem/femviewprovider/)
    INSTALL(FILES ${FemGuiPreferencePages_SRCS} DESTINATION Mod/Fem/fempreferencepages/)
endif(BUILD_GUI)
